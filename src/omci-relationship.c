/* omci-relationship.c
 * Builds the per-capture table of OMCI Managed Entity instances and their
 * pointer relationships. A tap listener accumulates one
 * omci_me_instance_t per (ME class, instance) pair across the whole
 * capture, the same way omci_tools' MEStore.StoreManagedEntity does per
 * packet in that Go tool - this is the data layer the (future)
 * relationship diagram renders from.
 */

#include "omci-relationship.h"

#include <epan/tap.h>
#include <epan/wmem_scopes.h>
#include <wsutil/wslog.h>

/* From omci-me-evtocd.c: decodes one Received frame VLAN tag oper table
 * row's raw 16 bytes into its 15 G.988 fields - see process_evtocd_rule()
 * below, and that function's declare-at-point-of-use prototype comment in
 * omci-me-evtocd.c for the field order. */
void omci_me_evtocd_decode_rule_bits(const guint8 data[16], guint16 out[15]);

static int omci_relationship_tap_id = -1;

static wmem_map_t  *relationship_store = NULL; /* key: GUINT_TO_POINTER(class << 16 | instance) */
static wmem_list_t  *relationship_order = NULL;

static guint32
instance_key(guint16 me_class, guint16 me_instance)
{
    return ((guint32) me_class << 16) | me_instance;
}

/* register_tap_listener()'s reset_cb is meant to run once before a tap
 * "run" (an explicit retap cycle such as a GUI Statistics window opening,
 * or tshark's -z) starts processing packets - but tshark's default
 * single-pass `-r file` read never triggers that cycle: reset_cb doesn't
 * fire until final cleanup, *after* every packet has already gone
 * through relationship_packet_cb (confirmed by instrumenting both
 * callbacks and counting calls during development). So instead of relying
 * on reset_cb to allocate the store before the first packet, allocate it
 * lazily via ensure_store(), the first time anything actually needs it;
 * reset_cb just clears the pointers, which is all that's needed to start
 * a fresh store on the next capture file or explicit retap. */
static void
relationship_reset_cb(void *tapdata _U_)
{
    relationship_store = NULL;
    relationship_order = NULL;
}

static void
ensure_store(void)
{
    if (relationship_store == NULL) {
        relationship_store = wmem_map_new(wmem_file_scope(), g_direct_hash, g_direct_equal);
        relationship_order = wmem_list_new(wmem_file_scope());
    }
}

/* G.988 repeatedly defines a pointer's target as "IP host config data or
 * IPv6 host config data" (MAC Bridge Port Config Data's TP pointer, the
 * 802.1p Mapper's TP pointer, EVTOCD's associated ME pointer): the wire
 * format can't tell the two apart, so whichever ME file resolved the
 * pointer always reports the IPv4 class (134), and here - once, centrally,
 * matching every one of those call sites at once - it's retargeted to
 * IPv6 Host Config Data (347) if an instance with that same number exists
 * as class 347. omci_tools applies the identical override per Go call
 * site (see e.g. DissectMacBridgePortConfigData). */
static void
retarget_ipv6_host_config(omci_pointer_t *ptr)
{
    guint32 key;

    if (ptr->target_me_class != 134 || relationship_store == NULL)
        return;

    key = instance_key(347, ptr->target_instance);
    if (wmem_map_lookup(relationship_store, GUINT_TO_POINTER(key)) != NULL)
        ptr->target_me_class = 347;
}

/* G.988 defines a number of MEs purely by "this instance shares its
 * instance number with an instance of some other, fixed ME class" - no
 * attribute carries the target, so (like class 84 below) these are
 * synthesized centrally rather than through any ME's own
 * omci_pointer_resolver_t. Ported from the equivalent same-instance
 * special cases in omci_tools/internal/omci/me.go. */
typedef struct {
    guint16  me_class;
    guint16  target_class;
    gboolean explicit_pointer;
} same_instance_rule_t;

static const same_instance_rule_t same_instance_rules[] = {
    {  24, 11, FALSE }, /* EthernetPmHistoryData -> PptpEthernetUni */
    {  51, 45, FALSE }, /* MacBridgePmHistoryData -> MacBridgeServiceProfile */
    {  52, 47, FALSE }, /* MacBridgePortPmHistoryData -> MacBridgePortConfigData */
    {  79, 47, FALSE }, /* MacBridgePortFilterPreAssignTable -> MacBridgePortConfigData */
    {  82,  6, FALSE }, /* PptpVideoUni -> CircuitPack */
    {  89, 11, FALSE }, /* EthernetPmHistoryData2 -> PptpEthernetUni */
    { 140, 53, FALSE }, /* CallControlPmHistoryData -> PptpPotsUni */
    { 141, 53, FALSE }, /* VoipLineStatus -> PptpPotsUni */
    { 144, 53, FALSE }, /* RtpPMMonitorHistData -> PptpPotsUni */
    { 296, 11, TRUE  }, /* EthernetPMHistoryData3 -> PptpEthernetUni (omci_tools marks this one explicit, unlike the other PM history MEs above) */
};

/* Undoes capture_evtocd_vlan_tag_oper_table's hex encoding (see its
 * comment in omci-me-evtocd.c for why the row travels as hex rather than
 * raw bytes). Returns FALSE, leaving out untouched, if hex isn't exactly
 * 32 valid hex digits - defensive only; the capture side always produces
 * exactly that. */
static gboolean
hex_to_bytes16(const char *hex, guint8 out[16])
{
    int i;

    if (strlen(hex) != 32)
        return FALSE;
    for (i = 0; i < 16; i++) {
        int hi = g_ascii_xdigit_value(hex[i * 2]);
        int lo = g_ascii_xdigit_value(hex[i * 2 + 1]);
        if (hi < 0 || lo < 0)
            return FALSE;
        out[i] = (guint8) ((hi << 4) | lo);
    }
    return TRUE;
}

/* Direct port of omci_tools' compareAttributes(): identifies "the same
 * rule" by its Filter* fields alone (the ones a Delete row and the Add row
 * it deletes share), narrowed per tag type exactly as Go does - an
 * Untagged rule (both Filter priorities 15) ignores VID/TPID entirely; a
 * Single Tag rule (only Filter Outer Priority 15) still compares the
 * *Outer* VID/TPID, matching Go's own (slightly surprising, but kept for
 * parity) choice there rather than Inner. Symmetric in a/b, so either
 * argument order gives the same answer. */
static gboolean
evtocd_rule_matches(const omci_evtocd_rule_t *a, const omci_evtocd_rule_t *b)
{
    if (a->filter_outer_priority == 15 && a->filter_inner_priority == 15 &&
        a->filter_outer_priority == b->filter_outer_priority &&
        a->filter_inner_priority == b->filter_inner_priority) {
        return a->filter_ethertype == b->filter_ethertype &&
               a->filter_extended_criteria == b->filter_extended_criteria;
    }
    if (a->filter_outer_priority == 15 && a->filter_outer_priority == b->filter_outer_priority) {
        return a->filter_outer_vid == b->filter_outer_vid &&
               a->filter_outer_tpid_dei == b->filter_outer_tpid_dei &&
               a->filter_ethertype == b->filter_ethertype &&
               a->filter_extended_criteria == b->filter_extended_criteria;
    }
    return a->filter_outer_priority == b->filter_outer_priority &&
           a->filter_outer_vid == b->filter_outer_vid &&
           a->filter_outer_tpid_dei == b->filter_outer_tpid_dei &&
           a->filter_inner_priority == b->filter_inner_priority &&
           a->filter_inner_vid == b->filter_inner_vid &&
           a->filter_inner_tpid_dei == b->filter_inner_tpid_dei &&
           a->filter_ethertype == b->filter_ethertype &&
           a->filter_extended_criteria == b->filter_extended_criteria;
}

static gint
evtocd_rule_compare_cb(gconstpointer a, gconstpointer b)
{
    return evtocd_rule_matches((const omci_evtocd_rule_t *) a, (const omci_evtocd_rule_t *) b) ? 0 : 1;
}

/* EVTOCD (class 171) accumulates attribute 6's rows across every Set an
 * instance receives, one row per Set - matching omci_tools' DissectEVTOCD,
 * which feeds each decoded row through AddToLinkedList or
 * RemoveFromLinkedList depending on whether it is a delete row. G.988
 * marks a row as deleting a previously configured rule (rather than
 * configuring a new one) by setting its entire Treatment half - the row's
 * last 8 raw bytes - to all 1s; the matching stored rule (by Filter* key,
 * see evtocd_rule_matches) is then dropped instead of a new one being
 * added. raw_hex is the row's 32-hex-char capture (see
 * capture_evtocd_vlan_tag_oper_table in omci-me-evtocd.c). */
static void
process_evtocd_rule(omci_me_instance_t *inst, const char *raw_hex)
{
    guint8 raw[16];
    guint16 fields[15];
    omci_evtocd_rule_t rule;
    gboolean is_delete;
    int i;

    if (!hex_to_bytes16(raw_hex, raw))
        return;

    is_delete = TRUE;
    for (i = 8; i < 16; i++) {
        if (raw[i] != 0xFF) {
            is_delete = FALSE;
            break;
        }
    }

    omci_me_evtocd_decode_rule_bits(raw, fields);
    rule.filter_outer_priority    = fields[0];
    rule.filter_outer_vid         = fields[1];
    rule.filter_outer_tpid_dei    = fields[2];
    rule.filter_inner_priority    = fields[3];
    rule.filter_inner_vid         = fields[4];
    rule.filter_inner_tpid_dei    = fields[5];
    rule.filter_ethertype         = fields[6];
    rule.filter_extended_criteria = fields[7];
    rule.treatment_tags_to_remove = fields[8];
    rule.treatment_outer_priority = fields[9];
    rule.treatment_outer_vid      = fields[10];
    rule.treatment_outer_tpid_dei = fields[11];
    rule.treatment_inner_priority = fields[12];
    rule.treatment_inner_vid      = fields[13];
    rule.treatment_inner_tpid_dei = fields[14];

    if (inst->evtocd_rules == NULL)
        inst->evtocd_rules = wmem_list_new(wmem_file_scope());

    if (is_delete) {
        wmem_list_frame_t *f = wmem_list_find_custom(inst->evtocd_rules, &rule, evtocd_rule_compare_cb);
        if (f != NULL)
            wmem_list_remove_frame(inst->evtocd_rules, f);
    } else {
        omci_evtocd_rule_t *stored = wmem_new(wmem_file_scope(), omci_evtocd_rule_t);
        *stored = rule;
        wmem_list_append(inst->evtocd_rules, stored);
    }
}

static omci_me_instance_t *
get_or_create_instance(guint16 me_class, guint16 me_instance)
{
    guint32 key = instance_key(me_class, me_instance);
    omci_me_instance_t *inst;

    ensure_store();

    inst = (omci_me_instance_t *) wmem_map_lookup(relationship_store, GUINT_TO_POINTER(key));
    if (inst == NULL) {
        guint i;

        inst = wmem_new0(wmem_file_scope(), omci_me_instance_t);
        inst->me_class = me_class;
        inst->me_instance = me_instance;
        for (i = 0; i < 16; i++)
            inst->raw_attrs[i] = OMCI_RAW_UNSET;
        wmem_map_insert(relationship_store, GUINT_TO_POINTER(key), inst);
        wmem_list_append(relationship_order, inst);
    }
    return inst;
}

/* Merge one message's resolved pointers into an instance's accumulated
 * set, keyed by source_attr rather than replaced wholesale. An ME
 * instance is touched by several independent messages over a capture
 * (a Create, then one or more Sets, Get responses, MIB Upload Next...),
 * and each message's own raw_attrs snapshot only covers the attributes
 * *that message* actually carried - e.g. a Set that only updates MAC
 * Bridge Port Config Data's traffic-descriptor pointers (attributes 11
 * and 12) resolves nothing for attributes 1/3/4, but a flat "replace the
 * whole list" merge would still wipe out the pointers an earlier Create
 * had already resolved for those. Merging per source_attr keeps each
 * attribute's most recently seen pointer independently, matching
 * omci_tools' own model (a Go map keyed by attribute number). */
static void
merge_pointers(omci_me_instance_t *inst, const omci_pointer_t *incoming, guint incoming_count)
{
    guint i, j;

    for (i = 0; i < incoming_count; i++) {
        omci_pointer_t ptr = incoming[i];
        gboolean replaced = FALSE;

        retarget_ipv6_host_config(&ptr);

        for (j = 0; j < inst->pointer_count; j++) {
            if (inst->pointers[j].source_attr == ptr.source_attr) {
                inst->pointers[j] = ptr;
                replaced = TRUE;
                break;
            }
        }
        if (!replaced && inst->pointer_count < OMCI_MAX_POINTERS_PER_ME)
            inst->pointers[inst->pointer_count++] = ptr;
    }
}

/* UNI-G (264) has an implicit same-instance pointer to *whichever* of
 * PPTP Ethernet UNI (11) or PPTP POTS UNI (53) exists at that instance
 * number - unlike the fixed-target rules above, this needs to check the
 * store for which sibling actually exists, and (like
 * retarget_ipv6_host_config) must be re-evaluated whenever either side
 * shows up, regardless of arrival order. Mirrors omci_tools' DissectUniG. */
static void
sync_unig_pointer(guint16 instance)
{
    static const guint16 uni_classes[] = { 11, 53 };
    omci_me_instance_t *unig;
    guint i;

    if (relationship_store == NULL)
        return;

    unig = (omci_me_instance_t *) wmem_map_lookup(relationship_store,
               GUINT_TO_POINTER(instance_key(264, instance)));
    if (unig == NULL)
        return;

    for (i = 0; i < G_N_ELEMENTS(uni_classes); i++) {
        if (wmem_map_lookup(relationship_store, GUINT_TO_POINTER(instance_key(uni_classes[i], instance))) != NULL) {
            omci_pointer_t implicit = { 0 };
            implicit.target_me_class = uni_classes[i];
            implicit.target_instance = instance;
            implicit.explicit_pointer = FALSE;
            implicit.direction = OMCI_PTR_DIR_NONE;
            implicit.source_attr = 0;
            merge_pointers(unig, &implicit, 1);
            return;
        }
    }
}

static tap_packet_status
relationship_packet_cb(void *tapdata _U_, packet_info *pinfo _U_, epan_dissect_t *edt _U_,
                        const void *data, tap_flags_t flags _U_)
{
    const omci_relationship_tap_data_t *tap_data = (const omci_relationship_tap_data_t *) data;
    omci_me_instance_t *inst;
    guint i;

    if (tap_data == NULL)
        return TAP_PACKET_DONT_REDRAW;

    inst = get_or_create_instance(tap_data->me_class, tap_data->me_instance);
    if (inst == NULL)
        return TAP_PACKET_DONT_REDRAW;

    /* SetCreateBy, mirroring omci_tools/internal/report/ops.go: a Create,
     * Set or Set Table *request* (AR=1, always sent by the OLT) means the
     * OLT created or touched this instance; a MIB Upload Next *response*
     * (AK=1) is the ONU reporting an instance it created autonomously. */
    if (tap_data->ar == 1 &&
        (tap_data->msg_type == 4  /* Create */ ||
         tap_data->msg_type == 8  /* Set */ ||
         tap_data->msg_type == 29 /* Set Table */)) {
        if (inst->created_by == OMCI_CREATED_BY_ONU || inst->created_by == OMCI_CREATED_BY_BOTH)
            inst->created_by = OMCI_CREATED_BY_BOTH;
        else
            inst->created_by = OMCI_CREATED_BY_OLT;
    } else if (tap_data->msg_type == 14 /* MIB Upload Next */ && tap_data->ak == 1) {
        inst->created_by = OMCI_CREATED_BY_ONU;
    }

    merge_pointers(inst, tap_data->pointers, tap_data->pointer_count);

    /* VLAN Tagging Filter Data (84) has an implicit pointer to the MAC
     * Bridge Port Config Data (47) instance of the *same* instance
     * number - a same-instance-number convention G.988 states outright
     * rather than carrying in any attribute, so no omci_pointer_resolver_t
     * can express it (there is no attribute value to read). Synthesize it
     * here instead, same as every ME file's resolver would, using
     * source_attr 0 (reserved: no resolver ever tags a real attribute 0,
     * since G.988 attributes are numbered from 1). */
    if (tap_data->me_class == 84) {
        omci_pointer_t implicit = { 0 };
        implicit.target_me_class = 47;
        implicit.target_instance = tap_data->me_instance;
        implicit.explicit_pointer = FALSE;
        implicit.direction = OMCI_PTR_DIR_NONE;
        implicit.source_attr = 0;
        merge_pointers(inst, &implicit, 1);
    }

    /* The fixed-target same-instance-number MEs (PM history/status MEs
     * pointing at the UNI or bridge port they measure, etc.) - see
     * same_instance_rules' comment above. */
    for (i = 0; i < G_N_ELEMENTS(same_instance_rules); i++) {
        if (tap_data->me_class == same_instance_rules[i].me_class) {
            omci_pointer_t implicit = { 0 };
            implicit.target_me_class = same_instance_rules[i].target_class;
            implicit.target_instance = tap_data->me_instance;
            implicit.explicit_pointer = same_instance_rules[i].explicit_pointer;
            implicit.direction = OMCI_PTR_DIR_NONE;
            implicit.source_attr = 0;
            merge_pointers(inst, &implicit, 1);
            break;
        }
    }

    /* Multicast Subscriber Config Info (310) and Multicast Subscriber
     * Monitor (311) each have an implicit same-instance pointer whose
     * *target class* (not just whether it exists) depends on attribute 1's
     * own raw value: 802.1p Mapper Service Profile (130) when attribute 1
     * reads 1, else MAC Bridge Port Config Data (47). Mirrors
     * omci_tools' DissectMulticastSubscriberConfigInfo/-Monitor. */
    if (tap_data->me_class == 310 || tap_data->me_class == 311) {
        omci_pointer_t implicit = { 0 };
        guint32 attr1 = (tap_data->raw_attrs[0] != OMCI_RAW_UNSET) ? tap_data->raw_attrs[0] : inst->raw_attrs[0];
        implicit.target_me_class = (attr1 == 1) ? 130 : 47;
        implicit.target_instance = tap_data->me_instance;
        implicit.explicit_pointer = FALSE;
        implicit.direction = OMCI_PTR_DIR_NONE;
        implicit.source_attr = 0;
        merge_pointers(inst, &implicit, 1);
    }

    for (i = 0; i < 16; i++)
        if (tap_data->raw_attrs[i] != OMCI_RAW_UNSET)
            inst->raw_attrs[i] = tap_data->raw_attrs[i];

    for (i = 0; i < 16; i++)
        if (tap_data->raw_text[i] != NULL)
            inst->raw_text[i] = wmem_strdup(wmem_file_scope(), tap_data->raw_text[i]);

    /* EVTOCD's rule table (attribute 6, index 5) needs its own
     * add-or-delete accumulation across messages, not the "latest value
     * wins" merge above - see process_evtocd_rule(). */
    if (tap_data->me_class == 171 && tap_data->raw_text[5] != NULL)
        process_evtocd_rule(inst, tap_data->raw_text[5]);

    /* UniG's pointer (see sync_unig_pointer's comment) depends on which
     * of its two possible siblings exists; re-evaluate it whenever any of
     * the three classes involved is (re-)seen, regardless of arrival
     * order. */
    if (tap_data->me_class == 264 || tap_data->me_class == 11 || tap_data->me_class == 53)
        sync_unig_pointer(tap_data->me_instance);

    /* The override above can only fire once the pointed-to 347 instance
     * has itself been seen. If this message *is* that instance, re-check
     * every pointer stored so far, so the override still applies
     * regardless of which order instances arrived in. */
    if (tap_data->me_class == 347) {
        wmem_list_frame_t *f;

        for (f = wmem_list_head(relationship_order); f != NULL; f = wmem_list_frame_next(f)) {
            omci_me_instance_t *other = (omci_me_instance_t *) wmem_list_frame_data(f);

            for (i = 0; i < other->pointer_count; i++)
                retarget_ipv6_host_config(&other->pointers[i]);
        }
    }

    return TAP_PACKET_DONT_REDRAW;
}

void
omci_relationship_queue(packet_info *pinfo, const omci_relationship_tap_data_t *data)
{
    omci_relationship_tap_data_t *copy;

    if (!have_tap_listener(omci_relationship_tap_id))
        return;

    copy = wmem_new(pinfo->pool, omci_relationship_tap_data_t);
    *copy = *data;
    tap_queue_packet(omci_relationship_tap_id, pinfo, copy);
}

wmem_list_t *
omci_relationship_get_order(void)
{
    return relationship_order;
}

omci_me_instance_t *
omci_relationship_lookup(guint16 me_class, guint16 me_instance)
{
    if (relationship_store == NULL)
        return NULL;
    return (omci_me_instance_t *) wmem_map_lookup(relationship_store,
                                                   GUINT_TO_POINTER(instance_key(me_class, me_instance)));
}

void
omci_relationship_register_tap(int proto_omci _U_)
{
    GString *error;

    omci_relationship_tap_id = register_tap("omci_relationship");

    error = register_tap_listener("omci_relationship", NULL, NULL, 0,
                                   relationship_reset_cb, relationship_packet_cb, NULL, NULL);
    if (error != NULL) {
        ws_warning("omci: failed to register relationship tap listener: %s", error->str);
        g_string_free(error, TRUE);
    }
}
