/* omci-me-multicastoperprofile.c
 * Per-attribute dissection for the Multicast Operations Profile Managed
 * Entity (class 309).
 */

#include <epan/to_str.h>
#include "omci-me.h"

void omci_me_multicastoperprofile_register(int proto_omci);
const omci_attribute_t *omci_me_multicastoperprofile_attributes(void);

static int hf_multicastoperprofile_igmp_version = -1;
static int hf_multicastoperprofile_igmp_function = -1;
static int hf_multicastoperprofile_immediate_leave = -1;
static int hf_multicastoperprofile_upstream_igmp_tci = -1;
static int hf_multicastoperprofile_upstream_igmp_tag_control = -1;
static int hf_multicastoperprofile_upstream_igmp_rate = -1;
static int hf_multicastoperprofile_dynamic_access_control_list_table = -1;
static int hf_multicastoperprofile_static_access_control_list_table = -1;
static int hf_multicastoperprofile_lost_groups_list_table = -1;
static int hf_multicastoperprofile_robustness = -1;
static int hf_multicastoperprofile_querier_ip_address = -1;
static int hf_multicastoperprofile_query_interval = -1;
static int hf_multicastoperprofile_query_max_response_time = -1;
static int hf_multicastoperprofile_last_member_query_interval = -1;
static int hf_multicastoperprofile_unauthorized_join_request_behaviour = -1;
static int hf_multicastoperprofile_downstream_igmp_and_multicast_tci = -1;

static const value_string multicastoperprofile_igmp_version[] = {
    { 1,  "IGMP version 1 (deprecated)" },
    { 2,  "IGMP version 2" },
    { 3,  "IGMP version 3" },
    { 16, "MLD version 1" },
    { 17, "MLD version 2" },
    { 0, NULL }
};

static const value_string multicastoperprofile_igmp_function[] = {
    { 0, "Transparent IGMP snooping only" },
    { 1, "Snooping with proxy reporting (SPR)" },
    { 2, "IGMP proxy" },
    { 0, NULL }
};

static const value_string multicastoperprofile_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string multicastoperprofile_igmp_tag_control[] = {
    { 0, "Pass upstream IGMP/MLD traffic transparently (0)" },
    { 1, "Add a VLAN tag to upstream IGMP/MLD traffic (1)" },
    { 2, "Replace the entire TCI on upstream IGMP/MLD traffic (2)" },
    { 3, "Replace only the VLAN ID on upstream IGMP/MLD traffic (3)" },
    { 0, NULL }
};

static const value_string multicastoperprofile_forward_bool[] = {
    { 0, "Forward" },
    { 1, "Discard" },
    { 0, NULL }
};

/* Attribute 6 (Upstream IGMP rate): messages/second. */
static proto_item *
fmt_multicastoperprofile_upstream_igmp_rate(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                             guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u messages/second", raw);
}

/* Attributes 7/8 (Dynamic/Static access control list table): 24-byte row,
 * G.988 "set/row part" encoded table control word followed by one of three
 * row-part layouts, matching Go's dissectDynamicAccessControlListTable()/
 * dissectRowPart{0,1,2}(). Row parts 1/2's "IPv6 address" field is only 12
 * bytes (row bytes 2-13), which is neither a valid IPv4 nor IPv6 address
 * length - Go's net.IP.String() on it falls back to a "?"+hex string, not
 * reproduced here; the 12 raw bytes are shown as hex instead. */
static proto_item *
fmt_multicastoperprofile_access_control_list(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                              guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 table_control = tvb_get_ntohs(tvb, offset);
    guint8 set_ctrl = (table_control >> 14) & 0x03;
    guint8 row_part_id = (table_control >> 12) & 0x03;
    guint16 row_key = table_control & 0x07FF;
    char buf[320];
    int pos;

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);

    pos = g_snprintf(buf, sizeof(buf), "Row part ID: %u, Set ctrl: %u, Row key: %u",
                      row_part_id, set_ctrl, row_key);

    if (row_part_id == 0) {
        guint16 gem_port_id = tvb_get_ntohs(tvb, offset + 2);
        guint16 vlan_id = tvb_get_ntohs(tvb, offset + 4);
        guint32 imputed_bw = tvb_get_ntohl(tvb, offset + 18);

        pos += g_snprintf(buf + pos, sizeof(buf) - pos,
            "; GEM Port ID: %u, VLAN ID: %u, Source IP: %s, Destination IP Range: %s - %s, "
            "Imputed Group Bandwidth: %u bytes/sec",
            gem_port_id, vlan_id,
            tvb_ip_to_str(pinfo->pool, tvb, offset + 6),
            tvb_ip_to_str(pinfo->pool, tvb, offset + 10),
            tvb_ip_to_str(pinfo->pool, tvb, offset + 14),
            imputed_bw);
    } else if (row_part_id == 1 || row_part_id == 2) {
        const guint8 *addr = tvb_get_ptr(tvb, offset + 2, 12);
        char addr_hex[12 * 2 + 1];
        int i;

        for (i = 0; i < 12; i++) {
            g_snprintf(addr_hex + i * 2, 3, "%02x", addr[i]);
        }

        if (row_part_id == 1) {
            guint16 preview_length = tvb_get_ntohs(tvb, offset + 14);
            guint16 preview_repeat_time = tvb_get_ntohs(tvb, offset + 16);
            guint16 preview_repeat_count = tvb_get_ntohs(tvb, offset + 18);
            guint16 preview_reset_time = tvb_get_ntohs(tvb, offset + 20);

            pos += g_snprintf(buf + pos, sizeof(buf) - pos,
                "; IPv6 Source Address (12 bytes, hex): %s, Preview Length: %u, "
                "Repeat Time: %u, Repeat Count: %u, Reset Time: %u",
                addr_hex, preview_length, preview_repeat_time, preview_repeat_count, preview_reset_time);
        } else {
            pos += g_snprintf(buf + pos, sizeof(buf) - pos,
                "; IPv6 Destination Address (12 bytes, hex): %s", addr_hex);
        }
    } else {
        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "; Invalid or reserved Row Part ID");
    }

    proto_item_append_text(item, " (%s)", buf);
    return item;
}

/* Attribute 9 (Lost groups list table): 10 bytes, a single VLAN/source/
 * destination entry. */
static proto_item *
fmt_multicastoperprofile_lost_groups_list(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 vlan_id = tvb_get_ntohs(tvb, offset);

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": VLAN ID: %u, Source IP: %s, Multicast Destination IP: %s",
                            vlan_id,
                            tvb_ip_to_str(pinfo->pool, tvb, offset + 2),
                            tvb_ip_to_str(pinfo->pool, tvb, offset + 6));
    return item;
}

/* Attribute 10 (Robustness): 0 means "copy from upstream query messages". */
static proto_item *
fmt_multicastoperprofile_robustness(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                     guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
            "0 - copy the robustness value from query messages originating further upstream");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 11 (Querier IP address): plain 4-byte IPv4 address. */
static proto_item *
fmt_multicastoperprofile_querier_ip_address(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                             guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": %s", tvb_ip_to_str(pinfo->pool, tvb, offset));
    return item;
}

/* Attribute 12 (Query interval): 0 means "ONU Default". */
static proto_item *
fmt_multicastoperprofile_query_interval(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                         guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "0 - ONU Default");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u seconds", raw);
}

/* Attributes 13/14 (Query max response time / Last member query interval):
 * 0 means "ONU Default". */
static proto_item *
fmt_multicastoperprofile_milliseconds_or_default(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                  guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "0 - ONU Default");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u milliseconds", raw);
}

/* Attribute 16 (Downstream IGMP and multicast TCI): 1 byte control value
 * followed by a 2-byte TCI (VLAN ID/DEI/PCP). */
static proto_item *
fmt_multicastoperprofile_downstream_tci(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                         guint32 offset, guint16 length, int hf_attr)
{
    static const char *control_names[8] = {
        "Pass transparently",
        "Strip the outer VLAN tag",
        "Add a tag (specified by bytes 2-3)",
        "Replace the tag (specified by bytes 2-3)",
        "Replace only the VLAN ID (specified by bytes 2-3)",
        "Add a tag from the multicast service package table, else bytes 2-3",
        "Replace the tag from the multicast service package table, else bytes 2-3",
        "Replace only the VID from the multicast service package table, else bytes 2-3",
    };
    proto_item *item;
    guint8 control = tvb_get_guint8(tvb, offset);
    guint16 tci = tvb_get_ntohs(tvb, offset + 1);
    guint16 vid = tci & 0x0FFF;
    guint8 dei = (tci >> 12) & 0x01;
    guint8 pcp = (tci >> 13) & 0x07;
    guint32 raw = tvb_get_ntoh24(tvb, offset);

    item = proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
        "%s (%u); VLAN ID: %u, DEI: %u, PCP: %u",
        (control < 8) ? control_names[control] : "Reserved", control, vid, dei, pcp);
    return item;
}

static const omci_attribute_t multicastoperprofile_attrs[16] = {
    { &hf_multicastoperprofile_igmp_version,                       1, NULL, TRUE },
    { &hf_multicastoperprofile_igmp_function,                      1, NULL, TRUE },
    { &hf_multicastoperprofile_immediate_leave,                    1, NULL, TRUE },
    { &hf_multicastoperprofile_upstream_igmp_tci,                  2, NULL, TRUE },
    { &hf_multicastoperprofile_upstream_igmp_tag_control,          1, NULL, TRUE },
    { &hf_multicastoperprofile_upstream_igmp_rate,                 4, fmt_multicastoperprofile_upstream_igmp_rate, TRUE },
    { &hf_multicastoperprofile_dynamic_access_control_list_table, 24, fmt_multicastoperprofile_access_control_list },
    { &hf_multicastoperprofile_static_access_control_list_table,  24, fmt_multicastoperprofile_access_control_list },
    { &hf_multicastoperprofile_lost_groups_list_table,            10, fmt_multicastoperprofile_lost_groups_list },
    { &hf_multicastoperprofile_robustness,                         1, fmt_multicastoperprofile_robustness, TRUE },
    { &hf_multicastoperprofile_querier_ip_address,                 4, fmt_multicastoperprofile_querier_ip_address, TRUE },
    { &hf_multicastoperprofile_query_interval,                     4, fmt_multicastoperprofile_query_interval, TRUE },
    { &hf_multicastoperprofile_query_max_response_time,            4, fmt_multicastoperprofile_milliseconds_or_default, TRUE },
    { &hf_multicastoperprofile_last_member_query_interval,         4, fmt_multicastoperprofile_milliseconds_or_default },
    { &hf_multicastoperprofile_unauthorized_join_request_behaviour, 1, NULL },
    { &hf_multicastoperprofile_downstream_igmp_and_multicast_tci,  3, fmt_multicastoperprofile_downstream_tci },
};

const omci_attribute_t *
omci_me_multicastoperprofile_attributes(void)
{
    return multicastoperprofile_attrs;
}

void
omci_me_multicastoperprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_multicastoperprofile_igmp_version,
          { "IGMP version", "omci.multicastoperprofile.igmp_version", FT_UINT8, BASE_DEC,
            VALS(multicastoperprofile_igmp_version), 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_igmp_function,
          { "IGMP function", "omci.multicastoperprofile.igmp_function", FT_UINT8, BASE_DEC,
            VALS(multicastoperprofile_igmp_function), 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_immediate_leave,
          { "Immediate leave", "omci.multicastoperprofile.immediate_leave", FT_UINT8, BASE_DEC,
            VALS(multicastoperprofile_is_enabled), 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_upstream_igmp_tci,
          { "Upstream IGMP TCI", "omci.multicastoperprofile.upstream_igmp_tci", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_upstream_igmp_tag_control,
          { "Upstream IGMP tag control", "omci.multicastoperprofile.upstream_igmp_tag_control", FT_UINT8, BASE_DEC,
            VALS(multicastoperprofile_igmp_tag_control), 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_upstream_igmp_rate,
          { "Upstream IGMP rate", "omci.multicastoperprofile.upstream_igmp_rate", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_dynamic_access_control_list_table,
          { "Dynamic access control list table", "omci.multicastoperprofile.dynamic_access_control_list_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_static_access_control_list_table,
          { "Static access control list table", "omci.multicastoperprofile.static_access_control_list_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_lost_groups_list_table,
          { "Lost groups list table", "omci.multicastoperprofile.lost_groups_list_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_robustness,
          { "Robustness", "omci.multicastoperprofile.robustness", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_querier_ip_address,
          { "Querier IP address", "omci.multicastoperprofile.querier_ip_address", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_query_interval,
          { "Query interval", "omci.multicastoperprofile.query_interval", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_query_max_response_time,
          { "Query max response time", "omci.multicastoperprofile.query_max_response_time", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_last_member_query_interval,
          { "Last member query interval", "omci.multicastoperprofile.last_member_query_interval", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_unauthorized_join_request_behaviour,
          { "Unauthorized join request behaviour", "omci.multicastoperprofile.unauthorized_join_request_behaviour", FT_UINT8, BASE_DEC,
            VALS(multicastoperprofile_forward_bool), 0x0, NULL, HFILL } },
        { &hf_multicastoperprofile_downstream_igmp_and_multicast_tci,
          { "Downstream IGMP and multicast TCI", "omci.multicastoperprofile.downstream_igmp_and_multicast_tci", FT_UINT24, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
