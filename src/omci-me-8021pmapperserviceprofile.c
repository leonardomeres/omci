/* omci-me-8021pmapperserviceprofile.c
 * Per-attribute dissection for the 802.1P Mapper Service Profile Managed
 * Entity (class 130).
 */

#include "omci-me.h"

void omci_me_8021pmapperserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_8021pmapperserviceprofile_attributes(void);
guint omci_me_8021pmapperserviceprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_8021pmapperserviceprofile_tp_pointer = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p0 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p1 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p2 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p3 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p4 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p5 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p6 = -1;
static int hf_8021pmapperserviceprofile_iwtp_pointer_p7 = -1;
static int hf_8021pmapperserviceprofile_unmarked_frame_option = -1;
static int hf_8021pmapperserviceprofile_dscp_to_pbit_mapping = -1;
static int hf_8021pmapperserviceprofile_default_pbit_marking = -1;
static int hf_8021pmapperserviceprofile_tp_type = -1;

static const value_string mapper_unmarked_frame_option[] = {
    { 0, "Derive implied PCP field from DSCP bits of received frame" },
    { 1, "Set implied PCP field to the default P-bit assumption attribute" },
    { 0, NULL }
};

static const value_string mapper_tp_type[] = {
    { 0, "Mapper used for bridging-mapping (0)" },
    { 1, "Mapper directly associated with a PPTP Ethernet UNI (1)" },
    { 2, "Mapper directly associated with an IP host config data or IPv6 host config data ME (2)" },
    { 3, "Mapper directly associated with an Ethernet flow termination point (3)" },
    { 4, "Mapper directly associated with a PPTP xDSL UNI (4)" },
    { 5, "Reserved (5)" },
    { 6, "Mapper directly associated with a PPTP MoCA UNI (6)" },
    { 7, "Mapper directly associated with a virtual Ethernet interface point (7)" },
    { 8, "Mapper directly associated with an IW VCC termination point (8)" },
    { 9, "Mapper directly associated with an EFM bonding group (9)" },
    { 0, NULL }
};

/* Attribute 1 (TP pointer): 0 and 0xFFFF both mean "Bridging mapping". */
static proto_item *
fmt_8021pmapperserviceprofile_tp_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                          guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0xFFFF || raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Bridging mapping");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attributes 2-9 (Interwork TP pointer for P-bit priority 0-7): 0xFFFF
 * means "Discard". */
static proto_item *
fmt_8021pmapperserviceprofile_iwtp_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                            guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Discard (0xFFFF)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 11 (DSCP to P-bit mapping): 24 bytes, 64 3-bit groups (one per
 * DSCP value), packed LSB-first within each byte and spanning byte
 * boundaries - matches Go's dissectDscpToPbitMapping() bit layout exactly
 * (NOT the same convention as getBitsFromBytes used elsewhere in Go, which
 * is MSB-first; this field genuinely uses a different packing). */
static proto_item *
fmt_8021pmapperserviceprofile_dscp_to_pbit_mapping(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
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

/* Attribute 12 (Default P-bit marking): low 3 bits of the single byte. */
static proto_item *
fmt_8021pmapperserviceprofile_default_pbit_marking(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                     guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    guint8 pbit = raw & 0x07;

    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, pbit, "%u", pbit);
}

static const omci_attribute_t mapperserviceprofile_attrs[16] = {
    { &hf_8021pmapperserviceprofile_tp_pointer,              2, fmt_8021pmapperserviceprofile_tp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p0,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p1,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p2,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p3,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p4,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p5,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p6,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_iwtp_pointer_p7,         2, fmt_8021pmapperserviceprofile_iwtp_pointer, TRUE },
    { &hf_8021pmapperserviceprofile_unmarked_frame_option,   1, NULL, TRUE },
    { &hf_8021pmapperserviceprofile_dscp_to_pbit_mapping,   24, fmt_8021pmapperserviceprofile_dscp_to_pbit_mapping },
    { &hf_8021pmapperserviceprofile_default_pbit_marking,    1, fmt_8021pmapperserviceprofile_default_pbit_marking, TRUE },
    { &hf_8021pmapperserviceprofile_tp_type,                 1, NULL, TRUE },
};

const omci_attribute_t *
omci_me_8021pmapperserviceprofile_attributes(void)
{
    return mapperserviceprofile_attrs;
}

void
omci_me_8021pmapperserviceprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_8021pmapperserviceprofile_tp_pointer,
          { "TP pointer", "omci.8021pmapperserviceprofile.tp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p0,
          { "Interwork TP pointer for P-bit priority 0", "omci.8021pmapperserviceprofile.iwtp_pointer_p0", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p1,
          { "Interwork TP pointer for P-bit priority 1", "omci.8021pmapperserviceprofile.iwtp_pointer_p1", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p2,
          { "Interwork TP pointer for P-bit priority 2", "omci.8021pmapperserviceprofile.iwtp_pointer_p2", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p3,
          { "Interwork TP pointer for P-bit priority 3", "omci.8021pmapperserviceprofile.iwtp_pointer_p3", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p4,
          { "Interwork TP pointer for P-bit priority 4", "omci.8021pmapperserviceprofile.iwtp_pointer_p4", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p5,
          { "Interwork TP pointer for P-bit priority 5", "omci.8021pmapperserviceprofile.iwtp_pointer_p5", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p6,
          { "Interwork TP pointer for P-bit priority 6", "omci.8021pmapperserviceprofile.iwtp_pointer_p6", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_iwtp_pointer_p7,
          { "Interwork TP pointer for P-bit priority 7", "omci.8021pmapperserviceprofile.iwtp_pointer_p7", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_unmarked_frame_option,
          { "Unmarked frame option", "omci.8021pmapperserviceprofile.unmarked_frame_option", FT_UINT8, BASE_DEC,
            VALS(mapper_unmarked_frame_option), 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_dscp_to_pbit_mapping,
          { "DSCP to P-bit mapping", "omci.8021pmapperserviceprofile.dscp_to_pbit_mapping", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_default_pbit_marking,
          { "Default P-bit marking", "omci.8021pmapperserviceprofile.default_pbit_marking", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_8021pmapperserviceprofile_tp_type,
          { "TP Type", "omci.8021pmapperserviceprofile.tp_type", FT_UINT8, BASE_DEC,
            VALS(mapper_tp_type), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (TP pointer) is the actual pointer; its target class is
 * named by attribute 13 (TP type). Attribute 1 values 0 and 0xFFFF both
 * mean "bridging mapping" - no pointer. 134 is retargeted to IPv6 Host
 * Config Data (347) centrally, in omci-relationship.c, when that applies.
 * Mirrors omci_tools/internal/omci/me.go's Dissect8021PMapperServiceProfile. */
guint
omci_me_8021pmapperserviceprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                    omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    static const struct {
        guint8 tp_type;
        guint16 me_class;
    } tp_type_map[] = {
        { 1, 11  }, /* PPTP Ethernet UNI */
        { 2, 134 }, /* IP host config data */
        { 3, 286 },
        { 4, 98  },
        { 6, 162 },
        { 7, 329 }, /* VEIP */
        { 8, 14  },
        { 9, 418 },
    };
    guint16 tp_pointer;
    guint8 tp_type;
    guint i;

    if (raw_attrs[0] == OMCI_RAW_UNSET || raw_attrs[12] == OMCI_RAW_UNSET)
        return 0;

    tp_pointer = (guint16) raw_attrs[0];
    if (omci_pointer_is_null(tp_pointer))
        return 0;

    tp_type = (guint8) raw_attrs[12];
    for (i = 0; i < G_N_ELEMENTS(tp_type_map); i++) {
        if (tp_type_map[i].tp_type == tp_type) {
            out[0].target_me_class = tp_type_map[i].me_class;
            out[0].target_instance = tp_pointer;
            out[0].explicit_pointer = TRUE;
            out[0].direction = OMCI_PTR_DIR_NONE;
            out[0].source_attr = 1;
            return 1;
        }
    }
    return 0;
}
