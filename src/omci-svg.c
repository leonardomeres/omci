/* omci-svg.c
 * Builds a layered left-to-right diagram of the current capture's OMCI ME
 * instances and pointer relationships (from omci-relationship.c) and
 * writes it as SVG - the "zero external dependency" rendering path the
 * plan chose instead of shelling out to PlantUML/Graphviz like omci_tools
 * does. Mirrors omci_tools/internal/report/relationship.go's two modes
 * (simplified/complete), its creator-based box coloring, its explicit-vs-
 * implicit edge styling, and its "drop any ME with no edges at all"
 * behavior (there: PlantUML's "remove @unlinked"; here: a degree-0 node
 * filter before layout).
 *
 * Layout is a simplified layered (Sugiyama-style) placement: rank each
 * node by longest path from the graph's sources via Bellman-Ford-style
 * relaxation (capped at node-count iterations, so stray cycles can't
 * loop forever), bucket nodes by rank starting in first-seen order, then
 * reorder each bucket with a few barycenter sweeps to cut down on edge
 * crossings before the final x/y placement, which follows rank directly:
 * the diagram reads left to right as "packet enters the ONU at the UNI
 * (rank 0), flows right to the T-CONT (the pure sink everything chains
 * toward) that connects it to the OLT".
 */

#include "omci-svg.h"
#include "omci-relationship.h"
#include "omci-sequence.h"

#include <epan/packet.h>
#include <wsutil/report_message.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "omci-me-class-names.inc"

/* Same curated subset omci_tools' simplifiedMeList uses. */
static const guint16 simplified_me_classes[] = {
    11, 45, 47, 53, 84, 130, 134, 171, 262, 268, 266, 272, 277, 281, 329, 347
};

static gboolean
in_simplified_set(guint16 me_class)
{
    guint i;
    for (i = 0; i < G_N_ELEMENTS(simplified_me_classes); i++)
        if (simplified_me_classes[i] == me_class)
            return TRUE;
    return FALSE;
}

typedef struct {
    guint16 me_class;
    guint16 me_instance;
    const omci_me_instance_t *inst; /* NULL for a phantom (pointed-to but never-seen) node */
    guint   seq;                    /* first-seen order, for stable layout */
    guint   degree;
    gint    rank;                   /* signed: intermediate network-simplex shifts can go
                                      * negative before the final compaction normalizes them */
    GPtrArray *lines;               /* extra g_strdup'd content lines below the header */
    double  x, y, w, h;

    /* Scratch fields, each reused by exactly one ranking sub-phase and
     * reset before that phase runs - see rank_nodes() below. */
    gint8    dfs_state; /* cycle-breaking DFS: 0=unvisited, 1=on stack, 2=done */
    gboolean in_tree;   /* tight-spanning-tree construction */
    gboolean side;      /* network simplex: which side of the cut currently being cut-valued */
} svg_node_t;

typedef struct {
    svg_node_t *src;
    svg_node_t *dst;
    gboolean explicit_pointer;
    omci_pointer_direction_t direction;
} svg_edge_t;

static inline guint32
node_key(guint16 me_class, guint16 me_instance)
{
    return ((guint32) me_class << 16) | me_instance;
}

/* The UNI-side classes: physically where a packet enters the ONU, and the
 * fixed anchor for the left-hand end of the diagram (T-CONT, the pure
 * sink everything eventually chains to, anchors the right-hand end just by
 * being the longest path's end - these need the opposite treatment since
 * G.988 ME dont always only ever point to one of these from one direction,
 * e.g. MAC Bridge Port Config Data's tp_pointer, but occasionally directly,
 * e.g. EVTOCD's associated_me_pointer with assoc_type 2). A pointer to one
 * of these never constrains its rank: it is pinned to the edge of the
 * diagram regardless of how many different MEs happen to reference it,
 * rather than floating to wherever its first-seen referencer landed. */
static gboolean
is_uni_anchor_class(guint16 me_class)
{
    switch (me_class) {
    case 11:  /* PPTP Ethernet UNI */
    case 53:  /* PPTP POTS UNI */
    case 134: /* IP host config data */
    case 329: /* VEIP */
        return TRUE;
    default:
        return FALSE;
    }
}

static const char *
class_name(guint16 me_class)
{
    return val_to_str_const(me_class, omci_me_class_names, "Unknown");
}

/* A handful of G.988 class names are too long for a 240px box header
 * (notably EVTOCD's, which overflows it outright) - use the commonly-known
 * short acronym for those instead, same as the diagrams G.988 itself and
 * other OMCI tooling use. */
static const char *
display_name(guint16 me_class)
{
    switch (me_class) {
    case 171: return "EVTOCD"; /* Extended VLAN Tagging Operation Config Data */
    default:  return class_name(me_class);
    }
}

/* From omci-me-vlantaggingfilterdata.c: decodes a raw Forward operation
 * byte into the same "Tagged: ... | Untagged: ..." text the Wireshark
 * tree shows, without exposing that file's static value_string table -
 * same declare-at-point-of-use style as the *_resolve_pointer() externs
 * in packet-omci.c. */
const char *omci_me_vlantaggingfilterdata_forward_operation_str(guint32 raw);

/* Same declare-at-point-of-use style, for the remaining per-class value_string
 * decodes add_special_content shows below. */
const char *omci_me_gemportnetworkctp_direction_str(guint32 raw);
const char *omci_me_tcont_policy_str(guint32 raw);
const char *omci_me_gemiwtp_interworking_option_str(guint32 raw);
const char *omci_me_multicastgemiwtp_interworking_option_str(guint32 raw);
char *omci_me_evtocd_tpid_str(guint32 raw);
const char *omci_me_evtocd_downstream_mode_str(guint32 raw);

/* From packet-omci.c: the G.988 clause 11.2.2 Result/Reason text for a
 * response's error code, for the sequence diagram's NOK rows (see
 * omci_svg_generate_sequence below) - same declare-at-point-of-use style. */
const char *omci_result_code_str(guint8 code);

static char *
format_attr(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return g_strdup("?");
    return g_strdup_printf("%u", raw);
}

/* EVTOCD's (class 171) rule-table box content: a direct, line-for-line
 * port of omci_tools' getTagType/buildRule/formatExtendedVlan and their
 * four small formatDouble/SingleFilter/TreatmentPrio helpers (all in
 * internal/report/relationship.go), run over the rule rows
 * omci-relationship.c accumulates per instance (see its
 * process_evtocd_rule and omci_me_instance_t.evtocd_rules). Kept as a
 * faithful translation rather than "cleaned up" - including the handful
 * of odd spots (e.g. evtocd_format_double_filter_prio's inner==8 branch
 * printing inner's own "don't care" value, or the missing separator in
 * "Modify Tag: <vid>Insert Tag: <vid>") that look like bugs in the
 * original Go but are kept here so this renders identically to the
 * reference tool's own diagram. */
static const char *
evtocd_tag_type(const omci_evtocd_rule_t *r)
{
    if (r->filter_extended_criteria == 0) {
        if (r->filter_outer_priority == 15)
            return (r->filter_inner_priority == 15) ? "Untagged" : "Single Tag";
        return "Double Tag";
    }
    if (r->filter_extended_criteria == 1) {
        if (r->filter_outer_priority == 15)
            return (r->filter_inner_priority == 15) ? "Untagged DHCPv4 packet" : "Single Tag DHCPv4 packet";
        return "Double Tag DHCPv4 packet";
    }
    if (r->filter_extended_criteria == 2) {
        if (r->filter_outer_priority == 15)
            return (r->filter_inner_priority == 15) ? "Untagged DHCPv6 packet" : "Single Tag DHCPv6 packet";
        return "Double Tag DHCPv6 packet";
    }
    return "Unkown case"; /* matches omci_tools' own spelling - kept for parity, should not occur */
}

static char *
evtocd_format_double_filter_prio(guint16 inner, guint16 outer)
{
    if (inner == 8 && outer == 8)
        return g_strdup("No filter on priority");
    if (inner == 8)
        return g_strdup_printf("Filter on inner priority: %u", inner);
    if (outer == 8)
        return g_strdup_printf("Filter on outer priority: %u", outer);
    return g_strdup_printf("Filter on priorities - Inner Priority: %u - Outer Priority: %u", inner, outer);
}

static char *
evtocd_format_single_filter_prio(guint16 inner)
{
    if (inner == 8)
        return g_strdup("No filter on priority");
    return g_strdup_printf("Filter on inner priority: %u", inner);
}

static char *
evtocd_format_double_treatment_prio(guint16 inner, guint16 outer)
{
    if (inner == 10 && outer == 10)
        return g_strdup("Inner Priority: Derive from DSCP Field - Outer Priority: Derive from DSCP Field");
    if (inner == 10)
        return g_strdup_printf("Inner Priority: Derive from DSCP Field - Outer Priority: %u", outer);
    if (outer == 10)
        return g_strdup_printf("Inner Priority: %u - Outer Priority: Derive from DSCP Field", inner);
    if (inner == 8 && outer == 9)
        return g_strdup("Insert priorities: Copy inner priority - Outer Priority: Copy outer priority");
    if (inner == 8)
        return g_strdup_printf("Insert priorities: Copy inner priority - Outer Priority: %u", outer);
    if (outer == 9)
        return g_strdup_printf("Insert Inner Priority: %u - Outer Priority: Copy Outer Priority", inner);
    return g_strdup_printf("Inner Priority: %u - Outer Priority: %u", inner, outer);
}

static char *
evtocd_format_single_treatment_prio(guint16 inner)
{
    if (inner == 10)
        return g_strdup("Add Inner Priority: Derive from DSCP Field");
    if (inner == 8)
        return g_strdup("Copy inner priority");
    return g_strdup_printf("Add Inner Priority: %u", inner);
}

static char *
evtocd_build_rule(const omci_evtocd_rule_t *r)
{
    const char *tag_type = evtocd_tag_type(r);
    GString *rule;
    char *filter_inner_vid, *filter_outer_vid;
    char treatment_inner_vid[16], treatment_outer_vid[16];
    char *tmp, *tmp2;

    /* Handle default drop rules. */
    if (r->treatment_tags_to_remove == 3) {
        if (r->filter_outer_priority == 14)
            return g_strdup("Default Drop Double Tag rule");
        if (r->filter_inner_priority == 14)
            return g_strdup("Default Drop One Tag rule");
        if (r->filter_outer_priority == 15 && r->filter_inner_priority == 15)
            return g_strdup("Default Drop Untagged rule");
    }

    rule = g_string_new(NULL);
    g_string_append_printf(rule, "Match %s\n", tag_type);

    filter_inner_vid = (r->filter_inner_vid == 4096) ? g_strdup("Any") : g_strdup_printf("%u", r->filter_inner_vid);
    filter_outer_vid = (r->filter_outer_vid == 4096) ? g_strdup("Any") : g_strdup_printf("%u", r->filter_outer_vid);
    g_snprintf(treatment_inner_vid, sizeof(treatment_inner_vid), "%u", r->treatment_inner_vid);
    g_snprintf(treatment_outer_vid, sizeof(treatment_outer_vid), "%u", r->treatment_outer_vid);

    if (g_str_has_prefix(tag_type, "Untagged")) {
        if (r->treatment_outer_priority != 15) {
            g_string_append_printf(rule, "Insert 2 tags\nInner VID: %s - Outer VID:%s\n",
                                    treatment_inner_vid, treatment_outer_vid);
            tmp = evtocd_format_double_treatment_prio(r->treatment_inner_priority, r->treatment_outer_priority);
            g_string_append_printf(rule, "%s\n", tmp);
            g_free(tmp);
        } else if (r->treatment_inner_priority != 15) {
            g_string_append_printf(rule, "Add an inner tag with VID: %s\n", treatment_inner_vid);
            tmp = evtocd_format_single_treatment_prio(r->treatment_inner_priority);
            g_string_append_printf(rule, "%s\n", tmp);
            g_free(tmp);
        } else {
            g_string_append(rule, "Default case, do nothing\n");
        }
    } else if (g_str_has_prefix(tag_type, "Single")) {
        if (r->filter_inner_priority == 14) {
            g_string_append(rule, "Default case, do nothing\n");
        } else {
            if (r->treatment_tags_to_remove == 0 && r->treatment_outer_priority == 15) {
                tmp = evtocd_format_single_filter_prio(r->filter_inner_priority);
                tmp2 = evtocd_format_single_treatment_prio(r->treatment_inner_priority);
                g_string_append_printf(rule, "Inner VID: %s | Insert 1 tag: %s\n%s | %s\n",
                                        filter_inner_vid, treatment_inner_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 0 && r->treatment_outer_priority != 15) {
                tmp = evtocd_format_single_filter_prio(r->filter_inner_priority);
                tmp2 = evtocd_format_double_treatment_prio(r->treatment_inner_priority, r->treatment_outer_priority);
                g_string_append_printf(rule, "Inner VID: %s | Insert 2 tags: %s - Outer VID: %s\n%s | %s\n",
                                        filter_inner_vid, treatment_inner_vid, treatment_outer_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 1 && r->treatment_outer_priority == 15 && r->treatment_inner_priority != 15) {
                tmp = evtocd_format_single_filter_prio(r->filter_inner_priority);
                tmp2 = evtocd_format_single_treatment_prio(r->treatment_inner_priority);
                g_string_append_printf(rule, "Inner VID: %s | Modify Tag: %s\n%s | %s\n",
                                        filter_inner_vid, treatment_inner_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 1 && r->treatment_outer_priority != 15 && r->treatment_inner_priority != 15) {
                tmp = evtocd_format_single_filter_prio(r->filter_inner_priority);
                tmp2 = evtocd_format_double_treatment_prio(r->treatment_inner_priority, r->treatment_outer_priority);
                g_string_append_printf(rule, "Inner VID: %s | Modify Tag: %sInsert Tag: %s\n%s | %s\n",
                                        filter_inner_vid, treatment_inner_vid, treatment_outer_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 1 && r->treatment_outer_priority == 15 && r->treatment_inner_priority == 15) {
                g_string_append_printf(rule, "Inner VID: %s | Remove Tag\n", filter_inner_vid);
            }
        }
    } else if (g_str_has_prefix(tag_type, "Double")) {
        if (r->filter_inner_priority == 14) {
            g_string_append(rule, "Default case, do nothing\n");
        } else {
            if (r->treatment_tags_to_remove == 0 && r->treatment_outer_priority == 15) {
                tmp = evtocd_format_double_filter_prio(r->filter_inner_priority, r->filter_outer_priority);
                tmp2 = evtocd_format_single_treatment_prio(r->treatment_inner_priority);
                g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Insert 1 tag: %s\n%s | %s\n",
                                        filter_inner_vid, filter_outer_vid, treatment_inner_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 0 && r->treatment_outer_priority != 15) {
                tmp = evtocd_format_double_filter_prio(r->filter_inner_priority, r->filter_outer_priority);
                tmp2 = evtocd_format_double_treatment_prio(r->treatment_inner_priority, r->treatment_outer_priority);
                g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Insert 2 tags: %s - Outer VID: %s\n%s | %s\n",
                                        filter_inner_vid, filter_outer_vid, treatment_inner_vid, treatment_outer_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 1 && r->treatment_outer_priority == 15 && r->treatment_inner_priority != 15) {
                tmp = evtocd_format_double_filter_prio(r->filter_inner_priority, r->filter_outer_priority);
                tmp2 = evtocd_format_single_treatment_prio(r->treatment_inner_priority);
                g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Modify Outer Tag: %s\n%s | %s\n",
                                        filter_inner_vid, filter_outer_vid, treatment_inner_vid, tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 2 && r->treatment_outer_priority != 15 && r->treatment_inner_priority != 15) {
                tmp = evtocd_format_double_filter_prio(r->filter_inner_priority, r->filter_outer_priority);
                tmp2 = evtocd_format_double_treatment_prio(r->treatment_inner_priority, r->treatment_outer_priority);
                if (r->treatment_outer_vid == 4096 && r->treatment_inner_vid == 4097) {
                    g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Swap both tags\n",
                                            filter_inner_vid, filter_outer_vid);
                } else {
                    g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Modify both tags: %s - Outer VID: %s\n",
                                            filter_inner_vid, filter_outer_vid, treatment_inner_vid, treatment_outer_vid);
                }
                g_string_append_printf(rule, "%s | %s\n", tmp, tmp2);
                g_free(tmp); g_free(tmp2);
            }
            if (r->treatment_tags_to_remove == 1 && r->treatment_outer_priority == 15 && r->treatment_inner_priority == 15) {
                g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Remove Outer Tag\n",
                                        filter_inner_vid, filter_outer_vid);
            }
            if (r->treatment_tags_to_remove == 2 && r->treatment_outer_priority == 15 && r->treatment_inner_priority == 15) {
                g_string_append_printf(rule, "Inner VID: %s - Outer VID: %s | Remove both tags\n",
                                        filter_inner_vid, filter_outer_vid);
            }
        }
    }

    g_string_append(rule, "--");
    g_free(filter_inner_vid);
    g_free(filter_outer_vid);
    return g_string_free(rule, FALSE);
}

/* Port of omci_tools' formatExtendedVlan: one evtocd_build_rule() per
 * still-active rule (see omci-relationship.c's evtocd_rules), each split
 * on its embedded newlines into separate box lines, skipping an
 * all-8191-VID row defensively (should already be gone from the list -
 * see process_evtocd_rule) and any rule whose built text exactly repeats
 * an earlier one (containsString in the Go source). */
static void
evtocd_append_rule_lines(GPtrArray *lines, wmem_list_t *rules)
{
    wmem_list_frame_t *f;
    GPtrArray *seen;

    if (rules == NULL)
        return;

    seen = g_ptr_array_new_with_free_func(g_free);
    for (f = wmem_list_head(rules); f != NULL; f = wmem_list_frame_next(f)) {
        const omci_evtocd_rule_t *r = (const omci_evtocd_rule_t *) wmem_list_frame_data(f);
        char *rule_text;
        gchar **rule_lines, **it;
        guint i;
        gboolean dup = FALSE;

        if (r->treatment_inner_vid == 8191 && r->treatment_outer_vid == 8191)
            continue;

        rule_text = evtocd_build_rule(r);

        for (i = 0; i < seen->len; i++) {
            if (strcmp((const char *) g_ptr_array_index(seen, i), rule_text) == 0) {
                dup = TRUE;
                break;
            }
        }
        if (dup) {
            g_free(rule_text);
            continue;
        }
        g_ptr_array_add(seen, g_strdup(rule_text));

        rule_lines = g_strsplit(rule_text, "\n", -1);
        for (it = rule_lines; *it != NULL; it++)
            g_ptr_array_add(lines, g_strdup(*it));
        g_strfreev(rule_lines);
        g_free(rule_text);
    }
    g_ptr_array_free(seen, TRUE);
}

/* Mirrors the hand-rolled special cases in omci_tools'
 * RelationshipDiagram_BuildClasses - limited here to the attributes that
 * are plain scalars packet-omci.c's raw_attrs[] snapshot can carry
 * (table/list and long-string attributes, e.g. EVTOCD's rule table or
 * LargeString's parts, aren't captured there and fall back to a plain
 * box, same as any other ME). */
static void
add_special_content(svg_node_t *node)
{
    const guint32 *raw = node->inst->raw_attrs;
    char *a;

    switch (node->me_class) {
    case 47: /* MAC Bridge Port Config Data */
        a = format_attr(raw[1]);
        g_ptr_array_add(node->lines, g_strdup_printf("Port Number: %s", a));
        g_free(a);
        break;
    case 268: /* GEM Port Network CTP */
        a = format_attr(raw[0]);
        g_ptr_array_add(node->lines, g_strdup_printf("Port ID: %s", a));
        g_free(a);
        g_ptr_array_add(node->lines,
                         g_strdup_printf("Direction: %s", omci_me_gemportnetworkctp_direction_str(raw[2])));
        break;
    case 262: /* T-CONT */
        a = format_attr(raw[0]);
        g_ptr_array_add(node->lines, g_strdup_printf("Alloc-ID: %s", a));
        g_free(a);
        g_ptr_array_add(node->lines,
                         g_strdup_printf("Policy: %s", omci_me_tcont_policy_str(raw[2])));
        break;
    case 266: /* GEM IW TP: unlabeled, like ME 84's Forward operation line -
               * matches omci_tools' RelationshipDiagram_BuildClasses exactly. */
        g_ptr_array_add(node->lines, g_strdup(omci_me_gemiwtp_interworking_option_str(raw[1])));
        break;
    case 281: /* Multicast GEM IW TP: same as above, but its own value_string
               * table (different meaning per entry than GEM IW TP's). */
        g_ptr_array_add(node->lines, g_strdup(omci_me_multicastgemiwtp_interworking_option_str(raw[1])));
        break;
    case 171: /* EVTOCD: rule lines first (see evtocd_append_rule_lines),
               * then the scalars, matching omci_tools' box order. */
        evtocd_append_rule_lines(node->lines, node->inst->evtocd_rules);
        a = omci_me_evtocd_tpid_str(raw[2]);
        g_ptr_array_add(node->lines, g_strdup_printf("Input TPID: %s", a));
        g_free(a);
        a = omci_me_evtocd_tpid_str(raw[3]);
        g_ptr_array_add(node->lines, g_strdup_printf("Output TPID: %s", a));
        g_free(a);
        g_ptr_array_add(node->lines,
                         g_strdup_printf("Downstream Mode: %s", omci_me_evtocd_downstream_mode_str(raw[4])));
        break;
    case 84: /* VLAN Tagging Filter Data: mimics omci_tools'
              * RelationshipDiagram_BuildClasses case 84 exactly - one
              * "Entry N: VLAN ID = ..., Priority = ..., CFI = ..." line
              * per configured VLAN filter list entry (node->inst->raw_text[0],
              * captured by capture_vlantaggingfilterdata_vlan_filter_list),
              * then the decoded Forward operation text, neither with any
              * extra label of its own. */
        if (node->inst->raw_text[0] != NULL && node->inst->raw_text[0][0] != '\0') {
            gchar **entry_lines = g_strsplit(node->inst->raw_text[0], "\n", -1);
            gchar **it;
            for (it = entry_lines; *it != NULL; it++)
                g_ptr_array_add(node->lines, g_strdup(*it));
            g_strfreev(entry_lines);
        }
        g_ptr_array_add(node->lines,
                         g_strdup(omci_me_vlantaggingfilterdata_forward_operation_str(raw[1])));
        break;
    default:
        break;
    }
}

static svg_node_t *
new_node(GPtrArray *nodes, guint16 me_class, guint16 me_instance, const omci_me_instance_t *inst, guint *seq)
{
    svg_node_t *n = g_new0(svg_node_t, 1);
    n->me_class = me_class;
    n->me_instance = me_instance;
    n->inst = inst;
    n->seq = (*seq)++;
    n->lines = g_ptr_array_new_with_free_func(g_free);
    if (inst != NULL)
        add_special_content(n);
    g_ptr_array_add(nodes, n);
    return n;
}

static const char *
node_fill_color(const svg_node_t *n)
{
    if (n->inst == NULL)
        return "#D3D3D3"; /* phantom: never actually seen in the capture */

    switch (n->inst->created_by) {
    case OMCI_CREATED_BY_OLT:  return "#FFFFE0";
    case OMCI_CREATED_BY_ONU:  return "#6495ED";
    case OMCI_CREATED_BY_BOTH: return "#FF6347";
    default:                   return "#90EE90"; /* unexpected: make it stand out, like the Go tool's default case */
    }
}

static void
xml_escape_into(GString *out, const char *s)
{
    for (; *s != '\0'; s++) {
        switch (*s) {
        case '&': g_string_append(out, "&amp;"); break;
        case '<': g_string_append(out, "&lt;"); break;
        case '>': g_string_append(out, "&gt;"); break;
        case '"': g_string_append(out, "&quot;"); break;
        default:  g_string_append_c(out, *s); break;
        }
    }
}

#define SVG_MARGIN       20
#define SVG_LEGEND_H     130
#define SVG_COL_W        240
#define SVG_COL_GAP      110
#define SVG_ROW_GAP      26
#define SVG_LINE_H       16
#define SVG_HEADER_H     22
#define SVG_PAD          10

/* No real font metrics are available to this pure-SVG-text generator (it
 * emits plain, non-reflowing <text> elements - everything is laid out up
 * front, in C, from scratch), so a box wide enough for its longest line
 * (header or content) is estimated from character count rather than
 * measured: ~6.5px/char comfortably covers the mixed-case decoded text
 * these boxes show (e.g. ME 84's Forward operation text, easily 70+
 * characters) at the 11px content-line font size; the bold 12px header
 * gets a slightly wider estimate. Deliberately generous - better a
 * little wide than clipped. Growing the box to fit, rather than wrapping
 * the text into more lines, is what lets a long line widen its own
 * column instead of making every box in the diagram taller (see
 * omci_svg_generate's per-rank width pass, which this feeds). */
#define SVG_HEADER_PX_PER_CHAR  7.3
#define SVG_CONTENT_PX_PER_CHAR 6.5

static void
layout_node_size(svg_node_t *n)
{
    double w = SVG_COL_W;
    char *header;
    guint li;

    header = g_strdup_printf("%s (%u)", display_name(n->me_class), n->me_instance);
    w = MAX(w, (double) strlen(header) * SVG_HEADER_PX_PER_CHAR + 2 * SVG_PAD);
    g_free(header);

    for (li = 0; li < n->lines->len; li++) {
        const char *line = (const char *) g_ptr_array_index(n->lines, li);
        w = MAX(w, (double) strlen(line) * SVG_CONTENT_PX_PER_CHAR + 2 * SVG_PAD);
    }

    n->w = w;
    n->h = SVG_HEADER_H + (double) n->lines->len * SVG_LINE_H + 2 * SVG_PAD;
}

typedef struct {
    svg_node_t *node;
    double      key;
    guint       orig_index; /* tie-break, keeps the sort stable */
} svg_order_entry_t;

static gint
order_cmp(gconstpointer a, gconstpointer b)
{
    const svg_order_entry_t *ea = (const svg_order_entry_t *) a;
    const svg_order_entry_t *eb = (const svg_order_entry_t *) b;
    if (ea->key < eb->key) return -1;
    if (ea->key > eb->key) return 1;
    if (ea->orig_index < eb->orig_index) return -1;
    if (ea->orig_index > eb->orig_index) return 1;
    return 0;
}

static guint
index_in_bucket(GPtrArray *bucket, const svg_node_t *target)
{
    guint j;
    for (j = 0; j < bucket->len; j++)
        if (g_ptr_array_index(bucket, j) == target)
            return j;
    return 0;
}

static gint
guint_cmp(gconstpointer a, gconstpointer b)
{
    guint ua = *(const guint *) a;
    guint ub = *(const guint *) b;
    if (ua < ub) return -1;
    if (ua > ub) return 1;
    return 0;
}

static gint
gint_cmp(gconstpointer a, gconstpointer b)
{
    gint ia = *(const gint *) a;
    gint ib = *(const gint *) b;
    if (ia < ib) return -1;
    if (ia > ib) return 1;
    return 0;
}

/* Median (not mean) position, within ref_bucket, of n's neighbors that sit
 * in ref_rank - this is dot's median heuristic for crossing reduction,
 * which keeps symmetric structures symmetric better than a plain average.
 * A node with no such neighbor keeps its current index, so an isolated
 * node doesn't get yanked to one end of the bucket. For an even-sized
 * neighbor list of more than two, use dot's weighted-median formula so the
 * result leans toward whichever side has a tighter spread rather than
 * always splitting the two middle values evenly. */
static double
node_median(const svg_node_t *n, GPtrArray *edges, GPtrArray *ref_bucket,
            guint ref_rank, double fallback)
{
    GArray *pos = g_array_new(FALSE, FALSE, sizeof(guint));
    double result;
    guint i, m;

    for (i = 0; i < edges->len; i++) {
        svg_edge_t *e = (svg_edge_t *) g_ptr_array_index(edges, i);
        const svg_node_t *other = NULL;

        if (e->src == n && e->dst->rank == (gint) ref_rank)
            other = e->dst;
        else if (e->dst == n && e->src->rank == (gint) ref_rank)
            other = e->src;

        if (other != NULL) {
            guint p = index_in_bucket(ref_bucket, other);
            g_array_append_val(pos, p);
        }
    }

    m = pos->len;
    if (m == 0) {
        result = fallback;
    } else {
        g_array_sort(pos, guint_cmp);
        if (m % 2 == 1) {
            result = (double) g_array_index(pos, guint, m / 2);
        } else if (m == 2) {
            result = (g_array_index(pos, guint, 0) + g_array_index(pos, guint, 1)) / 2.0;
        } else {
            guint left = g_array_index(pos, guint, m / 2 - 1);
            guint right = g_array_index(pos, guint, m / 2);
            double left_span = (double) (left - g_array_index(pos, guint, 0));
            double right_span = (double) (g_array_index(pos, guint, m - 1) - right);
            if (left_span + right_span == 0)
                result = (left + right) / 2.0;
            else
                result = (left * right_span + right * left_span) / (left_span + right_span);
        }
    }

    g_array_free(pos, TRUE);
    return result;
}

static void
reorder_bucket_by_median(GPtrArray *bucket, GPtrArray *ref_bucket, guint ref_rank, GPtrArray *edges)
{
    GArray *entries = g_array_new(FALSE, FALSE, sizeof(svg_order_entry_t));
    guint i;

    for (i = 0; i < bucket->len; i++) {
        svg_order_entry_t entry;
        entry.node = (svg_node_t *) g_ptr_array_index(bucket, i);
        entry.orig_index = i;
        entry.key = node_median(entry.node, edges, ref_bucket, ref_rank, (double) i);
        g_array_append_val(entries, entry);
    }
    g_array_sort(entries, order_cmp);
    for (i = 0; i < bucket->len; i++)
        g_ptr_array_index(bucket, i) = g_array_index(entries, svg_order_entry_t, i).node;
    g_array_free(entries, TRUE);
}

/* Crossings between the two edge bundles leaving bucket[i] and bucket[i+1]
 * toward other_bucket (an adjacent rank), given those two nodes' current
 * left-to-right order. Only needs the edges incident to those two nodes,
 * which is what makes transpose()'s repeated swap-and-recheck cheap. */
static guint
local_crossings(GPtrArray *bucket, guint i, GPtrArray *other_bucket, guint other_rank, GPtrArray *edges)
{
    svg_node_t *a = (svg_node_t *) g_ptr_array_index(bucket, i);
    svg_node_t *b = (svg_node_t *) g_ptr_array_index(bucket, i + 1);
    GArray *a_pos = g_array_new(FALSE, FALSE, sizeof(guint));
    GArray *b_pos = g_array_new(FALSE, FALSE, sizeof(guint));
    guint k, m, crossings = 0;

    for (k = 0; k < edges->len; k++) {
        svg_edge_t *e = (svg_edge_t *) g_ptr_array_index(edges, k);
        const svg_node_t *who = NULL, *other = NULL;

        if (e->src == a && e->dst->rank == (gint) other_rank) { who = a; other = e->dst; }
        else if (e->dst == a && e->src->rank == (gint) other_rank) { who = a; other = e->src; }
        else if (e->src == b && e->dst->rank == (gint) other_rank) { who = b; other = e->dst; }
        else if (e->dst == b && e->src->rank == (gint) other_rank) { who = b; other = e->src; }

        if (other != NULL) {
            guint p = index_in_bucket(other_bucket, other);
            if (who == a)
                g_array_append_val(a_pos, p);
            else
                g_array_append_val(b_pos, p);
        }
    }

    for (k = 0; k < a_pos->len; k++)
        for (m = 0; m < b_pos->len; m++)
            if (g_array_index(a_pos, guint, k) > g_array_index(b_pos, guint, m))
                crossings++;

    g_array_free(a_pos, TRUE);
    g_array_free(b_pos, TRUE);
    return crossings;
}

/* dot's transpose step: repeatedly swap adjacent nodes within one rank
 * whenever doing so strictly reduces the crossing count against both
 * neighboring ranks, until a full pass makes no improving swap. Median
 * sweeps alone can leave easy local wins on the table (e.g. two nodes
 * whose neighbor sets tie on median but would uncross if swapped); this
 * cleans those up. */
static void
transpose_bucket(GPtrArray *bucket, guint rank, GPtrArray *buckets, guint max_rank, GPtrArray *edges)
{
    GPtrArray *prev = (rank > 0) ? (GPtrArray *) g_ptr_array_index(buckets, rank - 1) : NULL;
    GPtrArray *next = (rank + 1 < max_rank) ? (GPtrArray *) g_ptr_array_index(buckets, rank + 1) : NULL;
    gboolean improved = TRUE;
    guint passes = 0;

    while (improved && passes < 4 && bucket->len > 1) {
        guint i;
        improved = FALSE;
        passes++;

        for (i = 0; i + 1 < bucket->len; i++) {
            guint before = 0, after = 0;
            gpointer tmp;

            if (prev) before += local_crossings(bucket, i, prev, rank - 1, edges);
            if (next) before += local_crossings(bucket, i, next, rank + 1, edges);

            tmp = g_ptr_array_index(bucket, i);
            g_ptr_array_index(bucket, i) = g_ptr_array_index(bucket, i + 1);
            g_ptr_array_index(bucket, i + 1) = tmp;

            if (prev) after += local_crossings(bucket, i, prev, rank - 1, edges);
            if (next) after += local_crossings(bucket, i, next, rank + 1, edges);

            if (after < before) {
                improved = TRUE; /* keep the swap */
            } else {
                tmp = g_ptr_array_index(bucket, i);
                g_ptr_array_index(bucket, i) = g_ptr_array_index(bucket, i + 1);
                g_ptr_array_index(bucket, i + 1) = tmp;
            }
        }
    }
}

/* Total crossings between every pair of edges spanning the same two
 * adjacent ranks, under the buckets' current order - used only to pick
 * the best ordering seen across reduce_crossings()'s iterations, since
 * median+transpose is not guaranteed to improve monotonically run over
 * run. O(edges^2) is fine here: these graphs are small and this only runs
 * a handful of times per diagram. */
static guint
total_crossings(GPtrArray *buckets, guint max_rank, GPtrArray *edges)
{
    guint total = 0, i, j;
    (void) max_rank; /* only used to size `buckets`, read via the edges' own ranks here */

    for (i = 0; i < edges->len; i++) {
        svg_edge_t *e1 = (svg_edge_t *) g_ptr_array_index(edges, i);
        guint lo1, pa1, pb1;
        GPtrArray *bucket1;

        if (e1->src->rank == e1->dst->rank || e1->src->rank + 1 != e1->dst->rank)
            if (e1->dst->rank + 1 != e1->src->rank)
                continue;

        lo1 = (guint) ((e1->src->rank < e1->dst->rank) ? e1->src->rank : e1->dst->rank);
        bucket1 = (GPtrArray *) g_ptr_array_index(buckets, lo1);
        if (e1->src->rank == (gint) lo1) {
            pa1 = index_in_bucket(bucket1, e1->src);
            pb1 = index_in_bucket((GPtrArray *) g_ptr_array_index(buckets, lo1 + 1), e1->dst);
        } else {
            pa1 = index_in_bucket(bucket1, e1->dst);
            pb1 = index_in_bucket((GPtrArray *) g_ptr_array_index(buckets, lo1 + 1), e1->src);
        }

        for (j = i + 1; j < edges->len; j++) {
            svg_edge_t *e2 = (svg_edge_t *) g_ptr_array_index(edges, j);
            guint lo2, pa2, pb2;
            GPtrArray *bucket2;

            if (e2->src->rank == e2->dst->rank || e2->src->rank + 1 != e2->dst->rank)
                if (e2->dst->rank + 1 != e2->src->rank)
                    continue;
            lo2 = (guint) ((e2->src->rank < e2->dst->rank) ? e2->src->rank : e2->dst->rank);
            if (lo2 != lo1)
                continue;

            bucket2 = (GPtrArray *) g_ptr_array_index(buckets, lo2);
            if (e2->src->rank == (gint) lo2) {
                pa2 = index_in_bucket(bucket2, e2->src);
                pb2 = index_in_bucket((GPtrArray *) g_ptr_array_index(buckets, lo2 + 1), e2->dst);
            } else {
                pa2 = index_in_bucket(bucket2, e2->dst);
                pb2 = index_in_bucket((GPtrArray *) g_ptr_array_index(buckets, lo2 + 1), e2->src);
            }

            if ((pa1 < pa2 && pb1 > pb2) || (pa1 > pa2 && pb1 < pb2))
                total++;
        }
    }

    return total;
}

static GPtrArray *
snapshot_buckets(GPtrArray *buckets)
{
    GPtrArray *snap = g_ptr_array_new();
    guint r;
    for (r = 0; r < buckets->len; r++) {
        GPtrArray *src = (GPtrArray *) g_ptr_array_index(buckets, r);
        GPtrArray *copy = g_ptr_array_sized_new(src->len);
        guint i;
        for (i = 0; i < src->len; i++)
            g_ptr_array_add(copy, g_ptr_array_index(src, i));
        g_ptr_array_add(snap, copy);
    }
    return snap;
}

static void
restore_buckets(GPtrArray *buckets, GPtrArray *snap)
{
    guint r;
    for (r = 0; r < buckets->len; r++) {
        GPtrArray *dst = (GPtrArray *) g_ptr_array_index(buckets, r);
        GPtrArray *src = (GPtrArray *) g_ptr_array_index(snap, r);
        guint i;
        g_ptr_array_set_size(dst, 0);
        for (i = 0; i < src->len; i++)
            g_ptr_array_add(dst, g_ptr_array_index(src, i));
    }
}

static void
free_snapshot(GPtrArray *snap)
{
    guint r;
    for (r = 0; r < snap->len; r++)
        g_ptr_array_free((GPtrArray *) g_ptr_array_index(snap, r), TRUE);
    g_ptr_array_free(snap, TRUE);
}

/* Graphviz dot's ordering phase: alternate median sweeps (down from rank 0,
 * then up) each followed by a transpose cleanup pass, for several
 * iterations - keeping the best (lowest total-crossing) ordering seen,
 * since this heuristic can wobble rather than monotonically improve. This
 * replaces the plain barycenter sweep, which only ever used the mean. */
static void
reduce_crossings(GPtrArray *buckets, guint max_rank, GPtrArray *edges)
{
    const guint iterations = 8;
    guint it, r;
    guint best_crossings = G_MAXUINT;
    GPtrArray *best = NULL;

    for (it = 0; it < iterations; it++) {
        guint crossings;

        if (it % 2 == 0) {
            for (r = 1; r < max_rank; r++) {
                reorder_bucket_by_median(
                    (GPtrArray *) g_ptr_array_index(buckets, r),
                    (GPtrArray *) g_ptr_array_index(buckets, r - 1), r - 1, edges);
                transpose_bucket((GPtrArray *) g_ptr_array_index(buckets, r), r, buckets, max_rank, edges);
            }
        } else {
            for (r = max_rank; r-- > 0; ) {
                if (r + 1 >= max_rank)
                    continue;
                reorder_bucket_by_median(
                    (GPtrArray *) g_ptr_array_index(buckets, r),
                    (GPtrArray *) g_ptr_array_index(buckets, r + 1), r + 1, edges);
                transpose_bucket((GPtrArray *) g_ptr_array_index(buckets, r), r, buckets, max_rank, edges);
            }
        }

        crossings = total_crossings(buckets, max_rank, edges);
        if (crossings < best_crossings) {
            best_crossings = crossings;
            if (best != NULL)
                free_snapshot(best);
            best = snapshot_buckets(buckets);
        }
    }

    if (best != NULL) {
        restore_buckets(buckets, best);
        free_snapshot(best);
    }
}

/* A same-rank edge (see the drawing code below) still deserves to sit
 * next to what it references rather than forcing its one shared edge to
 * snake past whatever row the ordinary crossing-reduction happened to
 * leave between them - that heuristic only ever looks at *adjacent*
 * ranks, so two nodes forced into the very same rank (e.g. EVTOCD's
 * associated_me_pointer landing directly on a VEIP that is itself pinned
 * to that rank regardless, see is_uni_anchor_class()) are invisible to
 * it. One pass is enough: move each such edge's source to sit directly
 * after its target in their shared bucket. */
static void
settle_same_rank_adjacency(GPtrArray *buckets, guint max_rank, GPtrArray *edges)
{
    guint i, r;

    for (r = 0; r < max_rank; r++) {
        GPtrArray *bucket = (GPtrArray *) g_ptr_array_index(buckets, r);

        for (i = 0; i < edges->len; i++) {
            svg_edge_t *e = (svg_edge_t *) g_ptr_array_index(edges, i);
            guint si, di;

            if (e->src == e->dst || e->src->rank != (gint) r || e->dst->rank != (gint) r)
                continue;

            si = index_in_bucket(bucket, e->src);
            di = index_in_bucket(bucket, e->dst);
            if (si == di + 1)
                continue; /* already directly after its target */

            g_ptr_array_remove_index(bucket, si);
            di = index_in_bucket(bucket, e->dst); /* may have shifted */
            g_ptr_array_insert(bucket, di + 1, e->src);
        }
    }
}

/* --- Rank assignment: Graphviz dot's network simplex -------------------
 * Replaces the old longest-path-plus-ad-hoc-tightening heuristic with
 * dot's real algorithm (Gansner/Koutsofios/North/Vo 1993): break ranking
 * cycles, find an initial feasible ranking (longest path still works fine
 * for that), build a tight spanning tree, then repeatedly swap out any
 * negative-cut-value tree edge for the minimum-slack edge crossing the
 * same cut the other way until none remain - the ranking that minimizes
 * total edge length among every ranking satisfying the ranking edges,
 * rather than one heuristic's particular pass order. */

typedef struct {
    svg_node_t *tail;
    svg_node_t *head;
    gboolean    in_tree;
} rank_edge_t;

static void
dfs_break_cycles(svg_node_t *node, GArray *rank_edges)
{
    guint i;

    node->dfs_state = 1; /* on the current DFS path */
    for (i = 0; i < rank_edges->len; i++) {
        rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
        if (re->tail != node)
            continue;
        if (re->head->dfs_state == 0) {
            dfs_break_cycles(re->head, rank_edges);
        } else if (re->head->dfs_state == 1) {
            /* back edge to an ancestor still on the stack: reverse it for
             * ranking purposes only - the rendered svg_edge_t is untouched. */
            svg_node_t *tmp = re->tail;
            re->tail = re->head;
            re->head = tmp;
        }
    }
    node->dfs_state = 2; /* finished */
}

static void
break_cycles(GPtrArray *nodes, GArray *rank_edges)
{
    guint i;

    for (i = 0; i < nodes->len; i++)
        ((svg_node_t *) g_ptr_array_index(nodes, i))->dfs_state = 0;
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        if (n->dfs_state == 0)
            dfs_break_cycles(n, rank_edges);
    }
}

static void
init_rank_longest_path(GPtrArray *nodes, GArray *rank_edges)
{
    guint i, r;

    for (i = 0; i < nodes->len; i++)
        ((svg_node_t *) g_ptr_array_index(nodes, i))->rank = 0;
    for (r = 0; r < nodes->len + 1; r++) {
        gboolean changed = FALSE;
        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            if (re->head->rank < re->tail->rank + 1) {
                re->head->rank = re->tail->rank + 1;
                changed = TRUE;
            }
        }
        if (!changed)
            break;
    }
}

/* Flood-fills ->side = TRUE over every node reachable from `start` using
 * only tree edges other than `excl` - one side of the cut that removing
 * `excl` from the tight spanning tree defines. Caller clears ->side on
 * every node first. */
static void
flood_tree_component(svg_node_t *start, GArray *rank_edges, const rank_edge_t *excl)
{
    GPtrArray *stack = g_ptr_array_new();
    guint i;

    start->side = TRUE;
    g_ptr_array_add(stack, start);
    while (stack->len > 0) {
        svg_node_t *cur = (svg_node_t *) g_ptr_array_index(stack, stack->len - 1);
        g_ptr_array_remove_index(stack, stack->len - 1);
        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            if (!re->in_tree || re == excl)
                continue;
            if (re->tail == cur && !re->head->side) {
                re->head->side = TRUE;
                g_ptr_array_add(stack, re->head);
            } else if (re->head == cur && !re->tail->side) {
                re->tail->side = TRUE;
                g_ptr_array_add(stack, re->tail);
            }
        }
    }
    g_ptr_array_free(stack, TRUE);
}

/* Cut value of tree edge `te`: split the tree into te->tail's component
 * and te->head's component, then +1 for every ranking edge crossing the
 * cut in te's own direction and -1 for every one crossing the opposite
 * way. Negative means re-routing through a cheaper edge shortens the
 * ranking overall. Leaves ->side set (TRUE on te->tail's side), which the
 * simplex loop below reuses right after finding a negative cut value
 * instead of re-flooding for the same cut. */
static gint
compute_cut_value(GPtrArray *nodes, GArray *rank_edges, const rank_edge_t *te)
{
    gint cut = 0;
    guint i;

    for (i = 0; i < nodes->len; i++)
        ((svg_node_t *) g_ptr_array_index(nodes, i))->side = FALSE;
    flood_tree_component(te->tail, rank_edges, te);

    for (i = 0; i < rank_edges->len; i++) {
        rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
        if (re->tail->side && !re->head->side)
            cut += 1;
        else if (!re->tail->side && re->head->side)
            cut -= 1;
    }
    return cut;
}

/* Grows a tight (zero-slack) spanning tree over every node reachable from
 * `seed` via rank_edges treated as undirected: repeatedly pull in any
 * zero-slack boundary edge, and whenever that stalls short of covering
 * everything reachable, shift the whole in-tree side by the minimum-
 * slack boundary edge's slack to make it tight, then resume. Capped at
 * nodes->len rounds (each adds at least one node), so this can't spin
 * forever even if the ranking edges turn out not to be feasible. */
static void
grow_tight_tree(svg_node_t *seed, GPtrArray *nodes, GArray *rank_edges)
{
    /* Nodes pulled into *this* seed's component specifically - the shift
     * step below must only move these, never every node anywhere that
     * happens to carry ->in_tree == TRUE, which also includes other,
     * already-finished components (e.g. an isolated is_uni_anchor_class()
     * node with no rank_edges at all, grown as its own trivial component
     * moments earlier) that have nothing to do with the cut being
     * tightened here. */
    GPtrArray *component = g_ptr_array_new();
    guint i, safety;

    seed->in_tree = TRUE;
    g_ptr_array_add(component, seed);

    for (safety = 0; safety < nodes->len + 1; safety++) {
        gboolean grew = TRUE;
        rank_edge_t *best = NULL;
        gint best_slack = 0;

        while (grew) {
            grew = FALSE;
            for (i = 0; i < rank_edges->len; i++) {
                rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
                gint slack;
                svg_node_t *newcomer = NULL;
                if (re->tail->in_tree == re->head->in_tree)
                    continue;
                slack = re->head->rank - re->tail->rank - 1;
                if (slack == 0) {
                    newcomer = re->tail->in_tree ? re->head : re->tail;
                    newcomer->in_tree = TRUE;
                    re->in_tree = TRUE;
                    g_ptr_array_add(component, newcomer);
                    grew = TRUE;
                }
            }
        }

        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            gint slack;
            if (re->tail->in_tree == re->head->in_tree)
                continue;
            slack = re->head->rank - re->tail->rank - 1;
            if (best == NULL || slack < best_slack) {
                best = re;
                best_slack = slack;
            }
        }
        if (best == NULL)
            break; /* every node reachable from seed is now in the tree */

        {
            gint delta = best->tail->in_tree ? best_slack : -best_slack;
            guint k;
            for (k = 0; k < component->len; k++) {
                svg_node_t *nd = (svg_node_t *) g_ptr_array_index(component, k);
                nd->rank += delta;
            }
        }
    }

    g_ptr_array_free(component, TRUE);
}

static void
build_tight_tree(GPtrArray *nodes, GArray *rank_edges)
{
    guint i;

    for (i = 0; i < nodes->len; i++)
        ((svg_node_t *) g_ptr_array_index(nodes, i))->in_tree = FALSE;
    for (i = 0; i < rank_edges->len; i++)
        g_array_index(rank_edges, rank_edge_t, i).in_tree = FALSE;

    for (i = 0; i < nodes->len; i++) {
        svg_node_t *seed = (svg_node_t *) g_ptr_array_index(nodes, i);
        if (!seed->in_tree)
            grow_tight_tree(seed, nodes, rank_edges);
    }
}

static void
network_simplex(GPtrArray *nodes, GArray *rank_edges)
{
    guint i;
    guint max_iterations = rank_edges->len * nodes->len + nodes->len * 4 + 64;
    guint iter;

    build_tight_tree(nodes, rank_edges);

    for (iter = 0; iter < max_iterations; iter++) {
        rank_edge_t *leaving = NULL;
        rank_edge_t *entering = NULL;
        gint entering_slack = 0;

        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            if (!re->in_tree)
                continue;
            if (compute_cut_value(nodes, rank_edges, re) < 0) {
                leaving = re;
                break; /* ->side is still set from this call, for `leaving` */
            }
        }
        if (leaving == NULL)
            break; /* optimal: no tree edge wants to improve */

        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            gint slack;
            if (re->in_tree || re == leaving)
                continue;
            /* crossing the same cut the opposite way to `leaving`: tail on
             * leaving's head-side, head on leaving's tail-side. */
            if (re->tail->side || !re->head->side)
                continue;
            slack = re->head->rank - re->tail->rank - 1;
            if (entering == NULL || slack < entering_slack) {
                entering = re;
                entering_slack = slack;
            }
        }
        if (entering == NULL)
            break; /* shouldn't happen for a feasible tight tree; stop rather than loop */

        for (i = 0; i < nodes->len; i++) {
            svg_node_t *nd = (svg_node_t *) g_ptr_array_index(nodes, i);
            if (!nd->side)
                nd->rank += entering_slack;
        }
        leaving->in_tree = FALSE;
        entering->in_tree = TRUE;
    }
}

/* Top-level rank assignment: builds the ranking-edge set (excluding any
 * edge into an is_uni_anchor_class() target - this diagram's one hand-
 * chosen "constraint=false" hint, which has to be decided before ranking
 * runs rather than discovered by it), runs cycle-breaking and network
 * simplex, then compacts away any rank left empty by the rank-shifting
 * above so the diagram never shows a pointlessly blank column. */
static void
rank_nodes(GPtrArray *nodes, GPtrArray *edges)
{
    GArray *rank_edges = g_array_new(FALSE, FALSE, sizeof(rank_edge_t));
    GArray *distinct;
    guint i;
    gint min_rank;

    for (i = 0; i < edges->len; i++) {
        svg_edge_t *e = (svg_edge_t *) g_ptr_array_index(edges, i);
        rank_edge_t re;
        if (e->src == e->dst || is_uni_anchor_class(e->dst->me_class))
            continue;
        re.tail = e->src;
        re.head = e->dst;
        re.in_tree = FALSE;
        g_array_append_val(rank_edges, re);
    }

    break_cycles(nodes, rank_edges);
    init_rank_longest_path(nodes, rank_edges);
    if (rank_edges->len > 0)
        network_simplex(nodes, rank_edges);

    /* A node with literally no rank_edges at all (every is_uni_anchor_class()
     * target whose only references got excluded above, plus anything else
     * equally unconstrained) is never positioned by the optimization above:
     * shifting such a node, or a whole component of them, changes nothing
     * in network simplex's total-edge-length objective, so it is free to
     * drift to whatever arbitrary rank its own trivial one-node tree
     * happened to end up at while some *other*, genuinely connected part
     * of the graph shifted past it. Pin every such node explicitly to the
     * current minimum rank so it always lands at the left edge of the
     * diagram, per is_uni_anchor_class()'s documented intent, rather than
     * at an arbitrary value nothing actually constrains. */
    {
        GHashTable *touched = g_hash_table_new(g_direct_hash, g_direct_equal);
        gint touched_min = G_MAXINT;

        for (i = 0; i < rank_edges->len; i++) {
            rank_edge_t *re = &g_array_index(rank_edges, rank_edge_t, i);
            g_hash_table_add(touched, re->tail);
            g_hash_table_add(touched, re->head);
        }
        for (i = 0; i < nodes->len; i++) {
            svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
            if (g_hash_table_contains(touched, n) && n->rank < touched_min)
                touched_min = n->rank;
        }
        if (touched_min == G_MAXINT)
            touched_min = 0; /* no rank_edges anywhere: nothing to anchor against */
        for (i = 0; i < nodes->len; i++) {
            svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
            if (!g_hash_table_contains(touched, n))
                n->rank = touched_min;
        }
        g_hash_table_destroy(touched);
    }

    g_array_free(rank_edges, TRUE);

    distinct = g_array_new(FALSE, FALSE, sizeof(gint));
    for (i = 0; i < nodes->len; i++) {
        gint rk = ((svg_node_t *) g_ptr_array_index(nodes, i))->rank;
        guint k;
        gboolean found = FALSE;
        for (k = 0; k < distinct->len; k++) {
            if (g_array_index(distinct, gint, k) == rk) {
                found = TRUE;
                break;
            }
        }
        if (!found)
            g_array_append_val(distinct, rk);
    }
    g_array_sort(distinct, gint_cmp);
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        guint k;
        for (k = 0; k < distinct->len; k++) {
            if (g_array_index(distinct, gint, k) == n->rank) {
                n->rank = (gint) k;
                break;
            }
        }
    }
    g_array_free(distinct, TRUE);

    /* Defensive: should already hold given the compaction above, but
     * guarantee non-negative ranks before the caller uses them as array
     * indices. */
    min_rank = G_MAXINT;
    for (i = 0; i < nodes->len; i++) {
        gint rk = ((svg_node_t *) g_ptr_array_index(nodes, i))->rank;
        if (rk < min_rank)
            min_rank = rk;
    }
    if (min_rank != 0 && min_rank != G_MAXINT) {
        for (i = 0; i < nodes->len; i++)
            ((svg_node_t *) g_ptr_array_index(nodes, i))->rank -= min_rank;
    }
}

gboolean
omci_svg_generate(const char *out_path, gboolean simplified)
{
    wmem_list_t *order = omci_relationship_get_order();
    GHashTable *by_key;
    GPtrArray *nodes, *edges;
    wmem_list_frame_t *f;
    guint seq = 0;
    guint i, r, max_rank = 0;
    GPtrArray *buckets;
    double *rank_w = NULL, *rank_x = NULL;
    FILE *fp;
    double canvas_w = SVG_MARGIN * 2 + SVG_COL_W;
    double canvas_h = SVG_MARGIN * 2 + SVG_LEGEND_H;
    GString *out;

    if (order == NULL || wmem_list_count(order) == 0) {
        report_failure("omci: no OMCI Managed Entities have been seen in this capture yet - "
                        "nothing to diagram.");
        return FALSE;
    }

    by_key = g_hash_table_new(g_direct_hash, g_direct_equal);
    nodes = g_ptr_array_new();
    edges = g_ptr_array_new_with_free_func(g_free);

    /* Pass 1: one node per ME instance the store has actually seen. */
    for (f = wmem_list_head(order); f != NULL; f = wmem_list_frame_next(f)) {
        omci_me_instance_t *inst = (omci_me_instance_t *) wmem_list_frame_data(f);
        svg_node_t *n = new_node(nodes, inst->me_class, inst->me_instance, inst, &seq);
        g_hash_table_insert(by_key, GUINT_TO_POINTER(node_key(inst->me_class, inst->me_instance)), n);
    }

    /* Pass 2: edges, filtered to the simplified class set in that mode,
     * same as RelationshipDiagram_BuildPointers{,_Simplified}. Complete
     * mode also mirrors the Go tool's phantom-node fallback for a
     * pointer whose target was never seen in the capture. */
    for (f = wmem_list_head(order); f != NULL; f = wmem_list_frame_next(f)) {
        omci_me_instance_t *inst = (omci_me_instance_t *) wmem_list_frame_data(f);
        svg_node_t *src = (svg_node_t *) g_hash_table_lookup(by_key,
                               GUINT_TO_POINTER(node_key(inst->me_class, inst->me_instance)));

        for (i = 0; i < inst->pointer_count; i++) {
            const omci_pointer_t *ptr = &inst->pointers[i];
            svg_node_t *dst;
            svg_edge_t *edge;

            if (simplified && (!in_simplified_set(inst->me_class) || !in_simplified_set(ptr->target_me_class)))
                continue;

            dst = (svg_node_t *) g_hash_table_lookup(by_key,
                      GUINT_TO_POINTER(node_key(ptr->target_me_class, ptr->target_instance)));
            if (dst == NULL) {
                if (simplified || ptr->target_instance == 0 || ptr->target_instance == 0xFFFF)
                    continue;
                dst = new_node(nodes, ptr->target_me_class, ptr->target_instance, NULL, &seq);
                g_hash_table_insert(by_key,
                    GUINT_TO_POINTER(node_key(ptr->target_me_class, ptr->target_instance)), dst);
            }

            edge = g_new0(svg_edge_t, 1);
            edge->src = src;
            edge->dst = dst;
            edge->explicit_pointer = ptr->explicit_pointer;
            edge->direction = ptr->direction;
            g_ptr_array_add(edges, edge);
            src->degree++;
            dst->degree++;
        }
    }

    /* Drop every ME with no edge at all, in or out - matches the Go
     * tool's "remove @unlinked" PlantUML directive. */
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        if (n->degree == 0) {
            g_ptr_array_remove_index_fast(nodes, i);
            i--;
        }
    }

    if (nodes->len == 0) {
        report_failure("omci: no ME relationships to diagram yet in %s mode "
                        "(try the other mode, or capture more traffic).",
                        simplified ? "simplified" : "complete");
        g_hash_table_destroy(by_key);
        g_ptr_array_free(edges, TRUE);
        g_ptr_array_free(nodes, TRUE);
        return FALSE;
    }

    /* Rank nodes via Graphviz dot's network simplex (see rank_nodes()
     * above) rather than a simplified heuristic. A pointer to a UNI-side
     * ME (is_uni_anchor_class()) never constrains the target's rank: that
     * ME is pinned to rank 0 regardless of how many different MEs
     * reference it (MAC Bridge Port Config Data's tp_pointer, EVTOCD's
     * associated_me_pointer, ...) or in what order they were seen, rather
     * than floating to wherever its first referencer happened to land. */
    rank_nodes(nodes, edges);

    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        layout_node_size(n);
        if ((guint) (n->rank + 1) > max_rank)
            max_rank = (guint) (n->rank + 1);
    }

    /* Bucket nodes by rank, in first-seen order - reduce_crossings() below
     * reorders each bucket from this starting point. */
    buckets = g_ptr_array_new_with_free_func((GDestroyNotify) g_ptr_array_unref);
    for (r = 0; r < max_rank; r++)
        g_ptr_array_add(buckets, g_ptr_array_new());
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        g_ptr_array_add((GPtrArray *) g_ptr_array_index(buckets, n->rank), n);
    }

    reduce_crossings(buckets, max_rank, edges);
    settle_same_rank_adjacency(buckets, max_rank, edges);

    /* Each column's own width is the widest box it holds (see
     * layout_node_size: a box grows to fit its longest line rather than
     * wrapping it), so a long line widens only its own column instead of
     * every column - and each later column's start shifts right by
     * however much wider than SVG_COL_W that made it, rather than
     * assuming every column is exactly SVG_COL_W wide. */
    rank_w = g_new(double, max_rank);
    rank_x = g_new(double, max_rank);
    for (r = 0; r < max_rank; r++) {
        GPtrArray *bucket = (GPtrArray *) g_ptr_array_index(buckets, r);
        double w = SVG_COL_W;

        for (i = 0; i < bucket->len; i++) {
            svg_node_t *n = (svg_node_t *) g_ptr_array_index(bucket, i);
            if (n->w > w)
                w = n->w;
        }
        rank_w[r] = w;
    }
    {
        double x = SVG_MARGIN;
        for (r = 0; r < max_rank; r++) {
            rank_x[r] = x;
            x += rank_w[r] + SVG_COL_GAP;
        }
    }

    for (r = 0; r < max_rank; r++) {
        GPtrArray *bucket = (GPtrArray *) g_ptr_array_index(buckets, r);
        /* Column position matches rank directly: rank 0 (UNI-side MEs,
         * and anything that only chains toward them) is the left-most
         * column, and the highest rank (T-CONT, the pure sink everything
         * chains toward) is the right-most - "packet enters the ONU at
         * the UNI, flows right to the T-CONT that connects it to the
         * OLT", the reading direction the diagram is meant to convey. */
        double x = rank_x[r];
        double y = SVG_MARGIN + SVG_LEGEND_H;

        for (i = 0; i < bucket->len; i++) {
            svg_node_t *n = (svg_node_t *) g_ptr_array_index(bucket, i);
            n->x = x;
            n->y = y;
            y += n->h + SVG_ROW_GAP;
        }
        if (y - SVG_ROW_GAP + SVG_MARGIN > canvas_h)
            canvas_h = y - SVG_ROW_GAP + SVG_MARGIN;
    }
    canvas_w = rank_x[max_rank - 1] + rank_w[max_rank - 1] + SVG_MARGIN;

    out = g_string_new(NULL);
    g_string_append_printf(out,
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%.0f\" height=\"%.0f\" "
        "viewBox=\"0 0 %.0f %.0f\" font-family=\"sans-serif\">\n"
        "<defs>\n"
        "<marker id=\"arrow\" viewBox=\"0 0 10 10\" refX=\"9\" refY=\"5\" "
        "markerWidth=\"8\" markerHeight=\"8\" orient=\"auto\">"
        "<path d=\"M0,0 L10,5 L0,10 z\" fill=\"#333333\"/></marker>\n"
        "</defs>\n"
        "<rect x=\"0\" y=\"0\" width=\"%.0f\" height=\"%.0f\" fill=\"white\"/>\n",
        canvas_w, canvas_h, canvas_w, canvas_h, canvas_w, canvas_h);

    g_string_append_printf(out,
        "<text x=\"%d\" y=\"18\" font-size=\"15\" font-weight=\"bold\">OMCI Relationship Diagram - %s</text>\n",
        SVG_MARGIN, simplified ? "Simplified" : "Complete");

    /* Legend, same four cases the Go tool's legend documents. */
    {
        int lx = SVG_MARGIN, ly = 28;
        const struct { const char *color; const char *text; } boxes[] = {
            { "#6495ED", "Created by ONU" },
            { "#FFFFE0", "Created by OLT" },
            { "#FF6347", "Created by ONU, Set by OLT" },
        };
        for (i = 0; i < G_N_ELEMENTS(boxes); i++) {
            g_string_append_printf(out,
                "<rect x=\"%d\" y=\"%d\" width=\"14\" height=\"14\" fill=\"%s\" stroke=\"black\"/>\n"
                "<text x=\"%d\" y=\"%d\" font-size=\"12\">%s</text>\n",
                lx, ly + (int) i * 18, boxes[i].color, lx + 20, ly + (int) i * 18 + 11, boxes[i].text);
        }
        g_string_append_printf(out,
            "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"black\" stroke-width=\"1.5\"/>\n"
            "<text x=\"%d\" y=\"%d\" font-size=\"12\">Explicit link</text>\n",
            lx, ly + 66, lx + 40, ly + 66, lx + 48, ly + 70);
        g_string_append_printf(out,
            "<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"black\" stroke-width=\"1.5\" stroke-dasharray=\"4,3\"/>\n"
            "<text x=\"%d\" y=\"%d\" font-size=\"12\">Implicit link</text>\n",
            lx, ly + 86, lx + 40, ly + 86, lx + 48, ly + 90);
    }

    /* Edges first, so node boxes draw on top of the lines' endpoints.
     * Which way to draw follows each node's actual, final x, which here
     * tracks rank directly: most pointers end up drawn left-to-right,
     * since the ME holding the pointer almost always ranks (and so sits)
     * left of what it points to - T-CONT-ward. A pointer to a UNI-side ME
     * is the one common exception (that ME is pinned to the left-hand
     * edge of the diagram, see is_uni_anchor_class() above), so it draws
     * right-to-left instead; no text label needed; the layout itself
     * conveys it. */
    for (i = 0; i < edges->len; i++) {
        svg_edge_t *e = (svg_edge_t *) g_ptr_array_index(edges, i);
        const char *dash = e->explicit_pointer ? "" : " stroke-dasharray=\"5,4\"";

        if (e->dst->x > e->src->x) {
            /* Target physically to the right of the source: draw from
             * the source's right edge to the target's left edge. */
            g_string_append_printf(out,
                "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" "
                "stroke=\"#333333\" stroke-width=\"1.5\"%s marker-end=\"url(#arrow)\"/>\n",
                e->src->x + e->src->w, e->src->y + e->src->h / 2,
                e->dst->x, e->dst->y + e->dst->h / 2, dash);
        } else if (e->dst->x < e->src->x) {
            /* Target physically to the left: draw from the source's left
             * edge to the target's right edge, arrowhead into the target. */
            g_string_append_printf(out,
                "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" "
                "stroke=\"#333333\" stroke-width=\"1.5\"%s marker-end=\"url(#arrow)\"/>\n",
                e->src->x, e->src->y + e->src->h / 2,
                e->dst->x + e->dst->w, e->dst->y + e->dst->h / 2, dash);
        } else {
            /* Same column (two nodes that land there for unrelated
             * reasons, e.g. a UNI-side ME referenced by something that
             * also shares its column, or a genuine stray cycle/self-
             * loop): route through the gap beside the column, an elbow
             * via each box's near edge, clear of any other node sharing
             * that column between src and dst. The left-hand gap is used
             * except in the left-most column itself, where there is none
             * to use - there, route through the gap on the right instead. */
            double ym1 = e->src->y + e->src->h / 2;
            double ym2 = e->dst->y + e->dst->h / 2;
            double nx1, nx2, x3;

            if (e->src->rank > 0) {
                nx1 = e->src->x;
                nx2 = e->dst->x;
                x3 = nx1 - 20;
            } else {
                nx1 = e->src->x + e->src->w;
                nx2 = e->dst->x + e->dst->w;
                x3 = nx1 + 20;
            }
            g_string_append_printf(out,
                "<path d=\"M%.1f,%.1f L%.1f,%.1f L%.1f,%.1f L%.1f,%.1f\" fill=\"none\" "
                "stroke=\"#333333\" stroke-width=\"1.5\"%s marker-end=\"url(#arrow)\"/>\n",
                nx1, ym1, x3, ym1, x3, ym2, nx2, ym2, dash);
        }
    }

    /* Node boxes. */
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        guint li;
        GString *header = g_string_new(NULL);

        g_string_append_printf(out,
            "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.1f\" height=\"%.1f\" fill=\"%s\" "
            "stroke=\"black\" stroke-width=\"1\"%s/>\n",
            n->x, n->y, n->w, n->h, node_fill_color(n), n->inst == NULL ? " stroke-dasharray=\"4,3\"" : "");

        xml_escape_into(header, display_name(n->me_class));
        g_string_append_printf(out,
            "<text x=\"%.1f\" y=\"%.1f\" font-size=\"12\" font-weight=\"bold\" text-anchor=\"middle\">%s (%u)</text>\n",
            n->x + n->w / 2, n->y + SVG_PAD + 12, header->str, n->me_instance);
        g_string_free(header, TRUE);

        if (n->inst == NULL) {
            g_string_append_printf(out,
                "<text x=\"%.1f\" y=\"%.1f\" font-size=\"11\" text-anchor=\"middle\" fill=\"#555555\">(not seen in capture)</text>\n",
                n->x + n->w / 2, n->y + SVG_PAD + 12 + SVG_LINE_H);
        } else {
            for (li = 0; li < n->lines->len; li++) {
                GString *line = g_string_new(NULL);
                xml_escape_into(line, (const char *) g_ptr_array_index(n->lines, li));
                g_string_append_printf(out,
                    "<text x=\"%.1f\" y=\"%.1f\" font-size=\"11\" text-anchor=\"middle\">%s</text>\n",
                    n->x + n->w / 2, n->y + SVG_PAD + 12 + (li + 1) * SVG_LINE_H, line->str);
                g_string_free(line, TRUE);
            }
        }
    }

    g_string_append(out, "</svg>\n");

    fp = fopen(out_path, "w");
    if (fp == NULL) {
        report_failure("omci: could not write %s: %s", out_path, g_strerror(errno));
    } else {
        fwrite(out->str, 1, out->len, fp);
        fclose(fp);
    }

    g_string_free(out, TRUE);
    for (i = 0; i < nodes->len; i++) {
        svg_node_t *n = (svg_node_t *) g_ptr_array_index(nodes, i);
        g_ptr_array_free(n->lines, TRUE);
        g_free(n);
    }
    g_ptr_array_free(nodes, TRUE);
    g_ptr_array_free(edges, TRUE);
    g_ptr_array_free(buckets, TRUE);
    g_hash_table_destroy(by_key);
    g_free(rank_w);
    g_free(rank_x);

    return TRUE;
}

/* ---- Sequence diagram -----------------------------------------------
 *
 * Renders omci-sequence.c's frame-ordered event list as a classic
 * two-lifeline sequence diagram - OLT on the left, ONU on the right,
 * time flowing top to bottom, one row per kept event - in the same
 * visual format as omci_tools' GenerateSequenceDiagram/sequence_diagram.puml
 * (see images/sequence.png in that repo): a solid arrow with a centered
 * "ClassName | OP" label for each request (red text for Delete), a
 * dashed arrow back with "ClassName | OK" for a clean ack, or a red
 * "ClassName | NOK" plus the G.988 Result/Reason text for a rejected one.
 * Unlike the relationship diagram, there is no graph to lay out - rows
 * just stack in arrival order - so this needs none of rank_nodes()'s
 * machinery above.
 */

#define SEQ_MARGIN           30
#define SEQ_HEADER_W         90
#define SEQ_HEADER_H         34
#define SEQ_ROW_H            50
#define SEQ_ERROR_EXTRA_H    18
#define SEQ_MIN_GAP          180
#define SEQ_LABEL_PX_PER_CHAR 6.3
#define SEQ_PAD              12

/* Same "Unknown" class fallback the relationship diagram uses
 * (class_name()), but formatted the way omci_tools' sequence.go does it
 * for an ME class with no dictionary entry: the numeric class ID
 * followed by "Unknown ME", e.g. "65305 Unknown ME" (see this repo's
 * ported screenshot of that exact case). Unlike the relationship
 * diagram's boxes, sequence labels use the full G.988 class name, not
 * display_name()'s shortened EVTOCD override - omci_tools doesn't
 * shorten it here either, and a sequence diagram's width is free to grow
 * with its longest label instead of being boxed in at a fixed column
 * width. Not static: omci-flowgraph.c reuses both this and seq_op_str
 * below, so Wireshark's native Flow Graph rows show identical text to
 * this SVG's. */
void
seq_append_class_name(GString *out, guint16 me_class)
{
    const char *name = class_name(me_class);

    if (strcmp(name, "Unknown") == 0)
        g_string_append_printf(out, "%u Unknown ME", me_class);
    else
        g_string_append(out, name);
}

const char *
seq_op_str(guint8 msg_type)
{
    switch (msg_type) {
    case 4:  return "CREATE";
    case 6:  return "DELETE";
    case 8:  return "SET";
    case 29: return "SET TABLE";
    default: return "?";
    }
}

gboolean
omci_svg_generate_sequence(const char *out_path)
{
    wmem_list_t *events = omci_sequence_get_events();
    wmem_list_frame_t *f;
    double olt_x, onu_x, max_label_px = 0.0, canvas_w, canvas_h, y;
    FILE *fp;
    GString *out;

    if (events == NULL || wmem_list_count(events) == 0) {
        report_failure("omci: no Create/Set/Delete/Set Table messages have been seen in this "
                        "capture yet - nothing to diagram.");
        return FALSE;
    }

    /* Pass 1: find the widest label, so the lifeline gap is wide enough
     * that no arrow's text overflows past the lifelines either side
     * (same "grow the layout to fit the content" approach as
     * layout_node_size() above, rather than wrapping or truncating). */
    for (f = wmem_list_head(events); f != NULL; f = wmem_list_frame_next(f)) {
        const omci_sequence_event_t *ev = (const omci_sequence_event_t *) wmem_list_frame_data(f);
        GString *label = g_string_new(NULL);
        double px;

        seq_append_class_name(label, ev->me_class);
        if (ev->ar == 1) {
            g_string_append_printf(label, " | %s", seq_op_str(ev->msg_type));
        } else {
            g_string_append(label, (ev->have_result && ev->result_code != 0) ? " | NOK" : " | OK");
        }
        px = (double) label->len * SEQ_LABEL_PX_PER_CHAR;
        if (px > max_label_px)
            max_label_px = px;

        if (ev->ak == 1 && ev->have_result && ev->result_code != 0) {
            const char *reason = omci_result_code_str(ev->result_code);
            px = (double) (strlen("Error: ") + strlen(reason)) * (SEQ_LABEL_PX_PER_CHAR - 1.0);
            if (px > max_label_px)
                max_label_px = px;
        }

        g_string_free(label, TRUE);
    }

    olt_x = SEQ_MARGIN + SEQ_HEADER_W / 2.0;
    onu_x = olt_x + MAX(SEQ_MIN_GAP, max_label_px + 2 * SEQ_PAD);
    canvas_w = onu_x + SEQ_HEADER_W / 2.0 + SEQ_MARGIN;

    canvas_h = SEQ_MARGIN + SEQ_HEADER_H; /* top box */
    for (f = wmem_list_head(events); f != NULL; f = wmem_list_frame_next(f)) {
        const omci_sequence_event_t *ev = (const omci_sequence_event_t *) wmem_list_frame_data(f);
        canvas_h += SEQ_ROW_H;
        if (ev->ak == 1 && ev->have_result && ev->result_code != 0)
            canvas_h += SEQ_ERROR_EXTRA_H;
    }
    canvas_h += SEQ_HEADER_H + SEQ_MARGIN; /* bottom box */

    out = g_string_new(NULL);
    g_string_append_printf(out,
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%.0f\" height=\"%.0f\" "
        "viewBox=\"0 0 %.0f %.0f\" font-family=\"sans-serif\">\n"
        "<defs>\n"
        "<marker id=\"seqarrow\" viewBox=\"0 0 10 10\" refX=\"9\" refY=\"5\" "
        "markerWidth=\"8\" markerHeight=\"8\" orient=\"auto\">"
        "<path d=\"M0,0 L10,5 L0,10 z\" fill=\"#333333\"/></marker>\n"
        "</defs>\n"
        "<rect x=\"0\" y=\"0\" width=\"%.0f\" height=\"%.0f\" fill=\"white\"/>\n",
        canvas_w, canvas_h, canvas_w, canvas_h, canvas_w, canvas_h);

    g_string_append_printf(out,
        "<text x=\"%.1f\" y=\"%.1f\" font-size=\"14\" font-weight=\"bold\" "
        "text-anchor=\"middle\">OMCI Sequence Diagram</text>\n",
        canvas_w / 2.0, SEQ_MARGIN * 0.6);

    /* Lifelines, dashed, spanning from the bottom of the top boxes to the
     * top of the bottom boxes. */
    g_string_append_printf(out,
        "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"#333333\" "
        "stroke-width=\"1\" stroke-dasharray=\"4,3\"/>\n",
        olt_x, (double) SEQ_MARGIN + SEQ_HEADER_H, olt_x, canvas_h - SEQ_MARGIN - SEQ_HEADER_H);
    g_string_append_printf(out,
        "<line x1=\"%.1f\" y1=\"%.1f\" x2=\"%.1f\" y2=\"%.1f\" stroke=\"#333333\" "
        "stroke-width=\"1\" stroke-dasharray=\"4,3\"/>\n",
        onu_x, (double) SEQ_MARGIN + SEQ_HEADER_H, onu_x, canvas_h - SEQ_MARGIN - SEQ_HEADER_H);

    /* Top and bottom OLT/ONU boxes. */
    {
        double top_y = SEQ_MARGIN;
        double bot_y = canvas_h - SEQ_MARGIN - SEQ_HEADER_H;
        const struct { double x; const char *label; } ends[2] = {
            { olt_x, "OLT" }, { onu_x, "ONU" }
        };
        guint ei;

        for (ei = 0; ei < 2; ei++) {
            g_string_append_printf(out,
                "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.0f\" height=\"%.0f\" fill=\"#EFEFEF\" "
                "stroke=\"black\" stroke-width=\"1\"/>\n",
                ends[ei].x - SEQ_HEADER_W / 2.0, top_y, (double) SEQ_HEADER_W, (double) SEQ_HEADER_H);
            g_string_append_printf(out,
                "<text x=\"%.1f\" y=\"%.1f\" font-size=\"13\" font-weight=\"bold\" "
                "text-anchor=\"middle\">%s</text>\n",
                ends[ei].x, top_y + SEQ_HEADER_H / 2.0 + 4.5, ends[ei].label);

            g_string_append_printf(out,
                "<rect x=\"%.1f\" y=\"%.1f\" width=\"%.0f\" height=\"%.0f\" fill=\"#EFEFEF\" "
                "stroke=\"black\" stroke-width=\"1\"/>\n",
                ends[ei].x - SEQ_HEADER_W / 2.0, bot_y, (double) SEQ_HEADER_W, (double) SEQ_HEADER_H);
            g_string_append_printf(out,
                "<text x=\"%.1f\" y=\"%.1f\" font-size=\"13\" font-weight=\"bold\" "
                "text-anchor=\"middle\">%s</text>\n",
                ends[ei].x, bot_y + SEQ_HEADER_H / 2.0 + 4.5, ends[ei].label);
        }
    }

    /* One row per kept event. */
    y = SEQ_MARGIN + SEQ_HEADER_H;
    for (f = wmem_list_head(events); f != NULL; f = wmem_list_frame_next(f)) {
        const omci_sequence_event_t *ev = (const omci_sequence_event_t *) wmem_list_frame_data(f);
        gboolean is_nok = (ev->ak == 1 && ev->have_result && ev->result_code != 0);
        gboolean is_delete_req = (ev->ar == 1 && ev->msg_type == 6);
        gboolean red = is_nok || is_delete_req;
        double row_h = SEQ_ROW_H + (is_nok ? SEQ_ERROR_EXTRA_H : 0);
        double arrow_y = y + row_h - (is_nok ? SEQ_ERROR_EXTRA_H : 0) - 14;
        double label_y = arrow_y - 6;
        double x_from, x_to;
        GString *label = g_string_new(NULL);
        GString *esc = g_string_new(NULL);

        seq_append_class_name(label, ev->me_class);
        if (ev->ar == 1) {
            g_string_append_printf(label, " | %s", seq_op_str(ev->msg_type));
            x_from = olt_x; x_to = onu_x;
        } else {
            g_string_append(label, is_nok ? " | NOK" : " | OK");
            x_from = onu_x; x_to = olt_x;
        }

        xml_escape_into(esc, label->str);
        g_string_append_printf(out,
            "<path d=\"M%.1f,%.1f L%.1f,%.1f\" fill=\"none\" stroke=\"#333333\" "
            "stroke-width=\"1.5\"%s marker-end=\"url(#seqarrow)\"/>\n",
            x_from, arrow_y, x_to, arrow_y, (ev->ak == 1) ? " stroke-dasharray=\"6,4\"" : "");
        g_string_append_printf(out,
            "<text x=\"%.1f\" y=\"%.1f\" font-size=\"12\" text-anchor=\"middle\"%s>%s</text>\n",
            (olt_x + onu_x) / 2.0, label_y, red ? " fill=\"#CC0000\"" : "", esc->str);

        if (is_nok) {
            GString *reason = g_string_new(NULL);
            GString *reason_esc = g_string_new(NULL);

            g_string_append_printf(reason, "Error: %s", omci_result_code_str(ev->result_code));
            xml_escape_into(reason_esc, reason->str);
            g_string_append_printf(out,
                "<text x=\"%.1f\" y=\"%.1f\" font-size=\"10\" font-style=\"italic\" "
                "text-anchor=\"middle\" fill=\"#CC0000\">%s</text>\n",
                (olt_x + onu_x) / 2.0, arrow_y + SEQ_ERROR_EXTRA_H - 4, reason_esc->str);

            g_string_free(reason, TRUE);
            g_string_free(reason_esc, TRUE);
        }

        g_string_free(label, TRUE);
        g_string_free(esc, TRUE);

        y += row_h;
    }

    g_string_append(out, "</svg>\n");

    fp = fopen(out_path, "w");
    if (fp == NULL) {
        report_failure("omci: could not write %s: %s", out_path, g_strerror(errno));
    } else {
        fwrite(out->str, 1, out->len, fp);
        fclose(fp);
    }

    g_string_free(out, TRUE);
    return TRUE;
}
