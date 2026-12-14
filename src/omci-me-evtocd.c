/* omci-me-evtocd.c
 * Per-attribute dissection for the Extended VLAN Tagging Operation
 * Configuration Data Managed Entity (class 171).
 */

#include "omci-me.h"

void omci_me_evtocd_register(int proto_omci);
const omci_attribute_t *omci_me_evtocd_attributes(void);
guint omci_me_evtocd_resolve_pointer(const guint32 raw_attrs[16],
                                     omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

/* Used by omci-svg.c's add_special_content for the Input/Output TPID and
 * Downstream mode lines, matching the Wireshark tree's own formatting
 * (fmt_evtocd_tpid's "0x%04X" and hf_evtocd_downstream_mode's
 * value_string respectively) without exposing fmt_evtocd_tpid or the
 * static evtocd_downstream_mode table themselves. "?" for an unset (or,
 * for the mode, out-of-range) raw value. Caller g_free()s the TPID
 * string, same convention as omci-svg.c's own format_attr(). */
char *omci_me_evtocd_tpid_str(guint32 raw);
const char *omci_me_evtocd_downstream_mode_str(guint32 raw);

/* Used by omci-relationship.c, which accumulates attribute 6's (Received
 * frame VLAN tag oper table) rows across every Set an EVTOCD instance
 * receives (one row per Set; see its omci_evtocd_rule_t and the
 * comment on capture_evtocd_vlan_tag_oper_table below for why the rows
 * arrive there hex-encoded rather than pre-decoded): decodes one 16-byte
 * row (G.988 clause 9.3.11; same bit layout fmt_evtocd_vlan_tag_oper_table
 * below uses for the Wireshark tree) into its 15 fields, written to
 * out[0..14] in this fixed order - Filter Outer Priority, Filter Outer
 * VID, Filter Outer TPID/DEI, Filter Inner Priority, Filter Inner VID,
 * Filter Inner TPID/DEI, Filter Ethertype, Filter Extended Criteria,
 * Treatment Tags to Remove, Treatment Outer Priority, Treatment Outer
 * VID, Treatment Outer TPID/DEI, Treatment Inner Priority, Treatment
 * Inner VID, Treatment Inner TPID/DEI - matching
 * omci_tools' definition.AtributeListEVTOCD field order exactly. */
void omci_me_evtocd_decode_rule_bits(const guint8 data[16], guint16 out[15]);

static int hf_evtocd_association_type = -1;
static int hf_evtocd_received_frame_vlan_tagging_operation_table_max_size = -1;
static int hf_evtocd_input_tpid = -1;
static int hf_evtocd_output_tpid = -1;
static int hf_evtocd_downstream_mode = -1;
static int hf_evtocd_received_frame_vlan_tag_oper_table = -1;
static int hf_evtocd_vtot_filter_outer_priority = -1;
static int hf_evtocd_vtot_filter_outer_vid = -1;
static int hf_evtocd_vtot_filter_outer_tpid_dei = -1;
static int hf_evtocd_vtot_filter_inner_priority = -1;
static int hf_evtocd_vtot_filter_inner_vid = -1;
static int hf_evtocd_vtot_filter_inner_tpid_dei = -1;
static int hf_evtocd_vtot_filter_ethertype = -1;
static int hf_evtocd_vtot_filter_extended_criteria = -1;
static int hf_evtocd_vtot_treatment_tags_to_remove = -1;
static int hf_evtocd_vtot_treatment_outer_priority = -1;
static int hf_evtocd_vtot_treatment_outer_vid = -1;
static int hf_evtocd_vtot_treatment_outer_tpid_dei = -1;
static int hf_evtocd_vtot_treatment_inner_priority = -1;
static int hf_evtocd_vtot_treatment_inner_vid = -1;
static int hf_evtocd_vtot_treatment_inner_tpid_dei = -1;
static int hf_evtocd_associated_me_pointer = -1;
static int hf_evtocd_dscp_to_pbit_mapping = -1;
static int hf_evtocd_enhanced_mode = -1;

static int ett_evtocd_vlan_tag_oper_table = -1;

static const value_string evtocd_association_type[] = {
    { 0,  "MAC bridge port configuration data" },
    { 1,  "IEEE 802.1p mapper service profile" },
    { 2,  "Physical path termination point Ethernet UNI (PPTP)" },
    { 3,  "IP host config data or IPv6 host config data" },
    { 4,  "Physical path termination point xDSL UNI" },
    { 5,  "GEM IW termination point" },
    { 6,  "Multicast GEM IW termination point" },
    { 7,  "Physical path termination point MoCA UNI" },
    { 8,  "Reserved" },
    { 9,  "Ethernet flow termination point" },
    { 10, "Virtual Ethernet interface point (VEIP)" },
    { 11, "MPLS pseudowire termination point" },
    { 12, "EFM bonding group" },
    { 0, NULL }
};

static const value_string evtocd_downstream_mode[] = {
    { 0, "Inverse of the Upstream (0)" },
    { 1, "All downstream frames are forwarded unmodified (1)" },
    { 2, "Filter on VID and P-bit; invert both on match, else forward unmodified (2)" },
    { 3, "Filter on VID only; invert VID, pass P-bits through, else forward unmodified (3)" },
    { 4, "Filter on P-bit only; invert P-bit, pass VID through, else forward unmodified (4)" },
    { 5, "Filter on VID and P-bit; invert both on match, else discard (5)" },
    { 6, "Filter on VID; invert VID, pass P-bits through, else discard (6)" },
    { 7, "Filter on P-bit only; invert P-bit, pass VID through, else discard (7)" },
    { 8, "Regardless of the filter rules, discard all downstream traffic (8)" },
    { 0, NULL }
};

static const value_string evtocd_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

/* Attributes 3/4 (Input/Output TPID): shown in hex, matching Go's
 * fmt.Sprintf("0x%04X", ...). */
static proto_item *
fmt_evtocd_tpid(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "0x%04X", raw);
}

/* MSB-first bitstream extraction, matching Go's getBitsFromBytes():
 * bit 0 is the MSB of byte 0, bit 7 its LSB, bit 8 the MSB of byte 1, etc. */
static guint32
evtocd_get_bits(const guint8 *data, int bit_offset, int bit_length)
{
    guint32 result = 0;
    int i;

    for (i = 0; i < bit_length; i++) {
        int byte_pos = (bit_offset + i) / 8;
        int bit_pos = 7 - ((bit_offset + i) % 8);
        int bit = (data[byte_pos] >> bit_pos) & 1;
        result = (result << 1) | (guint32) bit;
    }
    return result;
}

/* Attribute 6 (Received frame VLAN tag oper table): 16 bytes / 128 bits,
 * packed per the G.988 "Received frame VLAN tagging operation table" row
 * layout, MSB-first:
 *
 *   bits   0- 3  Filter Outer Priority   (4)
 *   bits   4-16  Filter Outer VID        (13)
 *   bits  17-19  Filter Outer TPID/DEI   (3)
 *   bits  20-31  [padding]               (12)
 *   bits  32-35  Filter Inner Priority   (4)
 *   bits  36-48  Filter Inner VID        (13)
 *   bits  49-51  Filter Inner TPID/DEI   (3)
 *   bits  52-55  Filter Ethertype        (4)
 *   bits  56-63  Filter Extended Criteria(8)
 *   bits  64-65  Treatment Tags to Remove(2)
 *   bits  66-75  [padding]               (10)
 *   bits  76-79  Treatment Outer Priority(4)
 *   bits  80-92  Treatment Outer VID     (13)
 *   bits  93-95  Treatment Outer TPID/DEI(3)
 *   bits  96-107 [padding]               (12)
 *   bits 108-111 Treatment Inner Priority(4)
 *   bits 112-124 Treatment Inner VID     (13)
 *   bits 125-127 Treatment Inner TPID/DEI(3)
 *
 * Go's own dissectVlanTaggingOperationTable() only populates an internal
 * struct used for other bookkeeping and always returns "" as its display
 * text for the Wireshark-tree-equivalent formatting below; the relationship
 * diagram box instead accumulates these rows per instance across every Set
 * and renders them through its own ported rule-text logic (see
 * omci-relationship.c and omci-svg.c's add_special_content). Both this
 * formatter and that accumulation share the one decode below, verified
 * bit-for-bit against definition.ReceivedFramefields and its padding rules
 * (128 bits total, matching the declared 16-byte attribute length exactly). */
void
omci_me_evtocd_decode_rule_bits(const guint8 data[16], guint16 out[15])
{
    out[0]  = (guint16) evtocd_get_bits(data, 0, 4);    /* Filter Outer Priority */
    out[1]  = (guint16) evtocd_get_bits(data, 4, 13);   /* Filter Outer VID */
    out[2]  = (guint16) evtocd_get_bits(data, 17, 3);   /* Filter Outer TPID/DEI */
    out[3]  = (guint16) evtocd_get_bits(data, 32, 4);   /* Filter Inner Priority */
    out[4]  = (guint16) evtocd_get_bits(data, 36, 13);  /* Filter Inner VID */
    out[5]  = (guint16) evtocd_get_bits(data, 49, 3);   /* Filter Inner TPID/DEI */
    out[6]  = (guint16) evtocd_get_bits(data, 52, 4);   /* Filter Ethertype */
    out[7]  = (guint16) evtocd_get_bits(data, 56, 8);   /* Filter Extended Criteria */
    out[8]  = (guint16) evtocd_get_bits(data, 64, 2);   /* Treatment Tags to Remove */
    out[9]  = (guint16) evtocd_get_bits(data, 76, 4);   /* Treatment Outer Priority */
    out[10] = (guint16) evtocd_get_bits(data, 80, 13);  /* Treatment Outer VID */
    out[11] = (guint16) evtocd_get_bits(data, 93, 3);   /* Treatment Outer TPID/DEI */
    out[12] = (guint16) evtocd_get_bits(data, 108, 4);  /* Treatment Inner Priority */
    out[13] = (guint16) evtocd_get_bits(data, 112, 13); /* Treatment Inner VID */
    out[14] = (guint16) evtocd_get_bits(data, 125, 3);  /* Treatment Inner TPID/DEI */
}

static proto_item *
fmt_evtocd_vlan_tag_oper_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    proto_tree *subtree;
    guint8 data[16];
    guint16 fields[15];
    static const int *hf_by_index[15] = {
        &hf_evtocd_vtot_filter_outer_priority,    &hf_evtocd_vtot_filter_outer_vid,
        &hf_evtocd_vtot_filter_outer_tpid_dei,    &hf_evtocd_vtot_filter_inner_priority,
        &hf_evtocd_vtot_filter_inner_vid,         &hf_evtocd_vtot_filter_inner_tpid_dei,
        &hf_evtocd_vtot_filter_ethertype,         &hf_evtocd_vtot_filter_extended_criteria,
        &hf_evtocd_vtot_treatment_tags_to_remove, &hf_evtocd_vtot_treatment_outer_priority,
        &hf_evtocd_vtot_treatment_outer_vid,      &hf_evtocd_vtot_treatment_outer_tpid_dei,
        &hf_evtocd_vtot_treatment_inner_priority, &hf_evtocd_vtot_treatment_inner_vid,
        &hf_evtocd_vtot_treatment_inner_tpid_dei,
    };
    int i;

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    subtree = proto_item_add_subtree(item, ett_evtocd_vlan_tag_oper_table);
    tvb_memcpy(tvb, data, offset, 16);
    omci_me_evtocd_decode_rule_bits(data, fields);

    /* Each sub-field is a non-byte-aligned bit slice of the 16-byte
     * attribute (see the layout table above), so every row is tied to the
     * full attribute's byte range rather than its own precise bit range. */
    for (i = 0; i < 15; i++)
        proto_tree_add_uint(subtree, *hf_by_index[i], tvb, offset, length, fields[i]);

    return item;
}

/* omci_attr_text_capture_t for the SVG relationship diagram: hex-encodes
 * the row's raw 16 bytes rather than its decoded fields. The decode
 * happens exactly once, in omci-relationship.c via
 * omci_me_evtocd_decode_rule_bits above, once the row has survived the
 * trip through the generic raw_text[16] snapshot - a plain NUL-terminated
 * string, which the raw bytes themselves are not: nearly every real row
 * contains an embedded zero byte (e.g. any field that happens to decode to
 * 0) that would silently truncate it. */
static gchar *
capture_evtocd_vlan_tag_oper_table(tvbuff_t *tvb, packet_info *pinfo, guint32 offset, guint16 length)
{
    static const char hex_digits[] = "0123456789abcdef";
    guint8 data[16];
    char hex[33];
    int i;

    if (length < 16)
        return NULL;
    tvb_memcpy(tvb, data, offset, 16);
    for (i = 0; i < 16; i++) {
        hex[i * 2]     = hex_digits[data[i] >> 4];
        hex[i * 2 + 1] = hex_digits[data[i] & 0x0F];
    }
    hex[32] = '\0';
    return wmem_strdup(pinfo->pool, hex);
}

/* Attribute 8 (DSCP to P-bit mapping): same 24-byte, 64x3-bit LSB-first
 * layout as class 130 attribute 11 (omci-me-8021pmapperserviceprofile.c). */
static proto_item *
fmt_evtocd_dscp_to_pbit_mapping(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint8 value[24];
    char buf[64 * 3];
    int pos = 0;
    int i;

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    tvb_memcpy(tvb, value, offset, 24);

    for (i = 0; i < 64; i++) {
        int start_bit = i * 3;
        int byte_index = start_bit / 8;
        int bit_offset = start_bit % 8;
        guint8 bit_group = (value[byte_index] >> bit_offset) & 0x07;

        if (bit_offset > 5) {
            bit_group |= (value[byte_index + 1] & (1 << (bit_offset - 6))) >> (bit_offset - 6);
        }
        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%s%u", (i == 0) ? "" : ",", bit_group);
    }
    proto_item_append_text(item, ": [%s]", buf);
    return item;
}

char *
omci_me_evtocd_tpid_str(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return g_strdup("?");
    return g_strdup_printf("0x%04X", raw);
}

const char *
omci_me_evtocd_downstream_mode_str(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return "?";
    return val_to_str_const((guint8) raw, evtocd_downstream_mode, "?");
}

static const omci_attribute_t evtocd_attrs[16] = {
    { &hf_evtocd_association_type,                                    1, NULL, TRUE },
    { &hf_evtocd_received_frame_vlan_tagging_operation_table_max_size, 2, NULL },
    { &hf_evtocd_input_tpid,                                          2, fmt_evtocd_tpid },
    { &hf_evtocd_output_tpid,                                         2, fmt_evtocd_tpid },
    { &hf_evtocd_downstream_mode,                                     1, NULL },
    { &hf_evtocd_received_frame_vlan_tag_oper_table,                 16, fmt_evtocd_vlan_tag_oper_table,
      FALSE, capture_evtocd_vlan_tag_oper_table },
    { &hf_evtocd_associated_me_pointer,                               2, NULL, TRUE },
    { &hf_evtocd_dscp_to_pbit_mapping,                               24, fmt_evtocd_dscp_to_pbit_mapping },
    { &hf_evtocd_enhanced_mode,                                       1, NULL },
};

const omci_attribute_t *
omci_me_evtocd_attributes(void)
{
    return evtocd_attrs;
}

void
omci_me_evtocd_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_evtocd_association_type,
          { "Association type", "omci.evtocd.association_type", FT_UINT8, BASE_DEC,
            VALS(evtocd_association_type), 0x0, NULL, HFILL } },
        { &hf_evtocd_received_frame_vlan_tagging_operation_table_max_size,
          { "Received frame VLAN tagging operation table max size", "omci.evtocd.received_frame_vlan_tagging_operation_table_max_size", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_input_tpid,
          { "Input TPID", "omci.evtocd.input_tpid", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_output_tpid,
          { "Output TPID", "omci.evtocd.output_tpid", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_downstream_mode,
          { "Downstream mode", "omci.evtocd.downstream_mode", FT_UINT8, BASE_DEC,
            VALS(evtocd_downstream_mode), 0x0, NULL, HFILL } },
        { &hf_evtocd_received_frame_vlan_tag_oper_table,
          { "Received frame VLAN tag oper table", "omci.evtocd.received_frame_vlan_tag_oper_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_outer_priority,
          { "Filter Outer Priority", "omci.evtocd.vtot.filter_outer_priority", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_outer_vid,
          { "Filter Outer VID", "omci.evtocd.vtot.filter_outer_vid", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_outer_tpid_dei,
          { "Filter Outer TPID/DEI", "omci.evtocd.vtot.filter_outer_tpid_dei", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_inner_priority,
          { "Filter Inner Priority", "omci.evtocd.vtot.filter_inner_priority", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_inner_vid,
          { "Filter Inner VID", "omci.evtocd.vtot.filter_inner_vid", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_inner_tpid_dei,
          { "Filter Inner TPID/DEI", "omci.evtocd.vtot.filter_inner_tpid_dei", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_ethertype,
          { "Filter Ethertype", "omci.evtocd.vtot.filter_ethertype", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_filter_extended_criteria,
          { "Filter Extended Criteria", "omci.evtocd.vtot.filter_extended_criteria", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_tags_to_remove,
          { "Treatment Tags to Remove", "omci.evtocd.vtot.treatment_tags_to_remove", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_outer_priority,
          { "Treatment Outer Priority", "omci.evtocd.vtot.treatment_outer_priority", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_outer_vid,
          { "Treatment Outer VID", "omci.evtocd.vtot.treatment_outer_vid", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_outer_tpid_dei,
          { "Treatment Outer TPID/DEI", "omci.evtocd.vtot.treatment_outer_tpid_dei", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_inner_priority,
          { "Treatment Inner Priority", "omci.evtocd.vtot.treatment_inner_priority", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_inner_vid,
          { "Treatment Inner VID", "omci.evtocd.vtot.treatment_inner_vid", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_vtot_treatment_inner_tpid_dei,
          { "Treatment Inner TPID/DEI", "omci.evtocd.vtot.treatment_inner_tpid_dei", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_associated_me_pointer,
          { "Associated ME pointer", "omci.evtocd.associated_me_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_dscp_to_pbit_mapping,
          { "DSCP to P-bit mapping", "omci.evtocd.dscp_to_pbit_mapping", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_evtocd_enhanced_mode,
          { "Enhanced Mode", "omci.evtocd.enhanced_mode", FT_UINT8, BASE_DEC,
            VALS(evtocd_is_enabled), 0x0, NULL, HFILL } },
    };

    static int *ett[] = {
        &ett_evtocd_vlan_tag_oper_table,
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
    proto_register_subtree_array(ett, array_length(ett));
}

/* Attribute 7 (Associated ME pointer) targets whichever class attribute 1
 * (Association type) names. 134 is retargeted to IPv6 Host Config Data
 * (347) centrally, in omci-relationship.c, when that applies. Mirrors
 * omci_tools/internal/omci/me.go's DissectEVTOCD. */
guint
omci_me_evtocd_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    static const struct {
        guint8 assoc_type;
        guint16 me_class;
    } assoc_type_map[] = {
        { 0, 47  }, /* MAC Bridge Port Config Data */
        { 1, 130 }, /* 802.1p Mapper Service Profile */
        { 2, 11  }, /* PPTP Ethernet UNI */
        { 3, 134 }, /* IP host config data */
        { 4, 98  },
        { 5, 266 }, /* GEM IW TP */
        { 6, 281 }, /* Multicast GEM IW TP */
        { 7, 162 },
        { 9, 286 },
        { 10, 329 }, /* VEIP */
        { 11, 333 },
        { 12, 418 },
    };
    guint8 assoc_type;
    guint i;

    if (raw_attrs[0] == OMCI_RAW_UNSET || raw_attrs[6] == OMCI_RAW_UNSET)
        return 0;

    assoc_type = (guint8) raw_attrs[0];
    for (i = 0; i < G_N_ELEMENTS(assoc_type_map); i++) {
        if (assoc_type_map[i].assoc_type == assoc_type) {
            out[0].target_me_class = assoc_type_map[i].me_class;
            out[0].target_instance = (guint16) raw_attrs[6];
            out[0].explicit_pointer = TRUE;
            out[0].direction = OMCI_PTR_DIR_NONE;
            out[0].source_attr = 7;
            return 1;
        }
    }
    return 0;
}
