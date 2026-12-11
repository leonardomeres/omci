/* omci-me-multicastsubscriberconfiginfo.c
 * Per-attribute dissection for the Multicast Subscriber Config Info
 * Managed Entity (class 310).
 */

#include <epan/to_str.h>
#include "omci-me.h"

void omci_me_multicastsubscriberconfiginfo_register(int proto_omci);
guint omci_me_multicastsubscriberconfiginfo_resolve_pointer(const guint32 raw_attrs[16],
                                                             omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_multicastsubscriberconfiginfo_attributes(void);

static int hf_multicastsubscriberconfiginfo_me_type = -1;
static int hf_multicastsubscriberconfiginfo_multicast_operations_profile_pointer = -1;
static int hf_multicastsubscriberconfiginfo_max_simultaneous_groups = -1;
static int hf_multicastsubscriberconfiginfo_max_multicast_bandwidth = -1;
static int hf_multicastsubscriberconfiginfo_bandwidth_enforcement = -1;
static int hf_multicastsubscriberconfiginfo_multicast_service_package_table = -1;
static int hf_multicastsubscriberconfiginfo_allowed_preview_groups_table = -1;

static const value_string multicastsubscriberconfiginfo_me_type[] = {
    { 0, "MAC bridge port config data" },
    { 1, "IEEE 802.1p mapper service profile" },
    { 0, NULL }
};

static const value_string multicastsubscriberconfiginfo_bandwidth_enforcement[] = {
    { 0, "Attempts to exceed the max multicast bandwidth must be counted but honoured" },
    { 1, "Attempts to exceed the max multicast bandwidth must be counted and denied" },
    { 0, NULL }
};

/* Attribute 3 (Max simultaneous groups): 0 means "No administrative
 * limit". */
static proto_item *
fmt_multicastsubscriberconfiginfo_max_simultaneous_groups(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                            guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "No administrative limit (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 4 (Max multicast bandwidth): 0 means "No administrative
 * limit". */
static proto_item *
fmt_multicastsubscriberconfiginfo_max_multicast_bandwidth(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                            guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "No administrative limit (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes/s", raw);
}

static const char *
multicastsubscriberconfiginfo_table_control_str(guint8 ctrl)
{
    switch (ctrl) {
        case 0x01: return "Write entry";
        case 0x02: return "Delete entry";
        case 0x03: return "Clear all entries";
        default:   return "Reserved";
    }
}

/* Attribute 6 (Multicast service package table): 20 bytes, one row. */
static proto_item *
fmt_multicastsubscriberconfiginfo_service_package_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                          guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 table_control = tvb_get_ntohs(tvb, offset);
    guint16 row_key = table_control & 0x3FFF;
    guint16 vid_uni = tvb_get_ntohs(tvb, offset + 2);
    guint16 max_simultaneous_groups = tvb_get_ntohs(tvb, offset + 4);
    guint32 max_multicast_bandwidth = tvb_get_ntohl(tvb, offset + 6);
    guint16 multicast_operations_profile_pointer = tvb_get_ntohs(tvb, offset + 10);
    char vid_uni_buf[48];
    char max_groups_buf[32];
    char max_bw_buf[48];

    switch (vid_uni) {
        case 0:      g_snprintf(vid_uni_buf, sizeof(vid_uni_buf), "Priority-tagged message, P bits ignored"); break;
        case 4096:   g_snprintf(vid_uni_buf, sizeof(vid_uni_buf), "Untagged messages only"); break;
        case 4097:   g_snprintf(vid_uni_buf, sizeof(vid_uni_buf), "Tagged messages only, VID ignored"); break;
        case 0xFFFF: g_snprintf(vid_uni_buf, sizeof(vid_uni_buf), "Unspecified"); break;
        default:     g_snprintf(vid_uni_buf, sizeof(vid_uni_buf), "%u", vid_uni); break;
    }
    if (max_simultaneous_groups == 0) {
        g_snprintf(max_groups_buf, sizeof(max_groups_buf), "No administrative limit");
    } else {
        g_snprintf(max_groups_buf, sizeof(max_groups_buf), "%u", max_simultaneous_groups);
    }
    if (max_multicast_bandwidth == 0) {
        g_snprintf(max_bw_buf, sizeof(max_bw_buf), "No administrative limit");
    } else {
        g_snprintf(max_bw_buf, sizeof(max_bw_buf), "%u bytes/s", max_multicast_bandwidth);
    }

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item,
        ": Table Control: %s (Row Key: %u); VID (UNI): %s; Max Simultaneous Groups: %s; "
        "Max Multicast Bandwidth: %s; Multicast Operations Profile Pointer: %u",
        multicastsubscriberconfiginfo_table_control_str((guint8) (table_control >> 14)),
        row_key, vid_uni_buf, max_groups_buf, max_bw_buf, multicast_operations_profile_pointer);
    return item;
}

/* Attribute 7 (Allowed preview groups table): 22 bytes, one row part (0 =
 * source/VLAN info, 1 = destination/duration info). */
static proto_item *
fmt_multicastsubscriberconfiginfo_preview_groups_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                                         guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 table_control = tvb_get_ntohs(tvb, offset);
    guint8 set_control = (table_control >> 14) & 0x03;
    guint8 row_part = (table_control >> 12) & 0x07;
    guint16 row_key = table_control & 0x07FF;
    char buf[256];
    int pos;

    pos = g_snprintf(buf, sizeof(buf), "Table Control: %s (Row Key: %u, Row Part: %u)",
                      multicastsubscriberconfiginfo_table_control_str(set_control), row_key, row_part);

    if (row_part == 0) {
        guint16 vlan_id_ani = tvb_get_ntohs(tvb, offset + 18) & 0x0FFF;
        guint16 vlan_id_uni = tvb_get_ntohs(tvb, offset + 20) & 0x0FFF;

        pos += g_snprintf(buf + pos, sizeof(buf) - pos,
            "; Source IP: %s; VLAN ID (ANI): %u; VLAN ID (UNI): %u",
            tvb_ip6_to_str(pinfo->pool, tvb, offset + 2), vlan_id_ani, vlan_id_uni);
    } else if (row_part == 1) {
        guint16 duration = tvb_get_ntohs(tvb, offset + 18);
        guint16 time_left = tvb_get_ntohs(tvb, offset + 20);

        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "; Destination IP: %s; ",
                           tvb_ip6_to_str(pinfo->pool, tvb, offset + 2));
        if (duration == 0) {
            g_snprintf(buf + pos, sizeof(buf) - pos, "Duration: Unlimited; Time Left: Not applicable");
        } else {
            g_snprintf(buf + pos, sizeof(buf) - pos, "Duration: %u minutes; Time Left: %u minutes",
                       duration, time_left);
        }
    } else {
        g_snprintf(buf + pos, sizeof(buf) - pos, "; Reserved Row Part");
    }

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, " (%s)", buf);
    return item;
}

static const omci_attribute_t multicastsubscriberconfiginfo_attrs[16] = {
    { &hf_multicastsubscriberconfiginfo_me_type,                              1, NULL, TRUE },
    { &hf_multicastsubscriberconfiginfo_multicast_operations_profile_pointer, 2, NULL, TRUE },
    { &hf_multicastsubscriberconfiginfo_max_simultaneous_groups,              2, fmt_multicastsubscriberconfiginfo_max_simultaneous_groups, TRUE },
    { &hf_multicastsubscriberconfiginfo_max_multicast_bandwidth,              4, fmt_multicastsubscriberconfiginfo_max_multicast_bandwidth, TRUE },
    { &hf_multicastsubscriberconfiginfo_bandwidth_enforcement,                1, NULL, TRUE },
    { &hf_multicastsubscriberconfiginfo_multicast_service_package_table,     20, fmt_multicastsubscriberconfiginfo_service_package_table },
    { &hf_multicastsubscriberconfiginfo_allowed_preview_groups_table,        22, fmt_multicastsubscriberconfiginfo_preview_groups_table },
};

const omci_attribute_t *
omci_me_multicastsubscriberconfiginfo_attributes(void)
{
    return multicastsubscriberconfiginfo_attrs;
}

void
omci_me_multicastsubscriberconfiginfo_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_multicastsubscriberconfiginfo_me_type,
          { "ME type", "omci.multicastsubscriberconfiginfo.me_type", FT_UINT8, BASE_DEC,
            VALS(multicastsubscriberconfiginfo_me_type), 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_multicast_operations_profile_pointer,
          { "Multicast operations profile pointer", "omci.multicastsubscriberconfiginfo.multicast_operations_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_max_simultaneous_groups,
          { "Max simultaneous groups", "omci.multicastsubscriberconfiginfo.max_simultaneous_groups", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_max_multicast_bandwidth,
          { "Max multicast bandwidth", "omci.multicastsubscriberconfiginfo.max_multicast_bandwidth", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_bandwidth_enforcement,
          { "Bandwidth enforcement", "omci.multicastsubscriberconfiginfo.bandwidth_enforcement", FT_UINT8, BASE_DEC,
            VALS(multicastsubscriberconfiginfo_bandwidth_enforcement), 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_multicast_service_package_table,
          { "Multicast service package table", "omci.multicastsubscriberconfiginfo.multicast_service_package_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscriberconfiginfo_allowed_preview_groups_table,
          { "Allowed preview groups table", "omci.multicastsubscriberconfiginfo.allowed_preview_groups_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (Multicast operations profile pointer) -> Multicast
 * operations profile (309). Mirrors omci_tools'
 * DissectMulticastSubscriberConfigInfo - except attribute 1's own
 * same-instance-number pointer (to MAC Bridge Port Config Data or the
 * 802.1p Mapper Service Profile, picked by attribute 1's own type-selector
 * value), which has no separate attribute value to resolve as a target
 * *instance* and is synthesized centrally instead (see
 * omci-relationship.c, the class 310/311 special case). */
guint
omci_me_multicastsubscriberconfiginfo_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[1] == OMCI_RAW_UNSET || omci_pointer_is_null(raw_attrs[1]))
        return 0;

    out[0].target_me_class = 309;
    out[0].target_instance = (guint16) raw_attrs[1];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 2;
    return 1;
}
