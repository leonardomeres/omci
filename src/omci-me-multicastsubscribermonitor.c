/* omci-me-multicastsubscribermonitor.c
 * Per-attribute dissection for the Multicast Subscriber Monitor
 * Managed Entity (class 311).
 */

#include "omci-me.h"
#include <epan/to_str.h>

void omci_me_multicastsubscribermonitor_register(int proto_omci);
const omci_attribute_t *omci_me_multicastsubscribermonitor_attributes(void);

static int hf_multicastsubscribermonitor_me_type = -1;
static int hf_multicastsubscribermonitor_current_multicast_bandwidth = -1;
static int hf_multicastsubscribermonitor_max_join_messages_counter = -1;
static int hf_multicastsubscribermonitor_bandwidth_exceeded_counter = -1;
static int hf_multicastsubscribermonitor_ipv4_active_group_list_table = -1;
static int hf_multicastsubscribermonitor_ipv6_active_group_list_table = -1;

static const value_string multicastsubscribermonitor_me_type[] = {
    { 0, "MAC bridge port config data" },
    { 1, "IEEE 802.1p mapper service profile" },
    { 0, NULL }
};

/* Attribute 2 (Current multicast bandwidth): plain bytes/s counter. */
static proto_item *
fmt_multicastsubscribermonitor_bandwidth(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                          guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u bytes/s", raw);
}

/* Attribute 5 (IPv4 active group list table): one fixed-format 24-byte
 * entry - VLAN ID, source IP, multicast destination IP, bandwidth estimate,
 * client IP, time since join. */
static proto_item *
fmt_multicastsubscribermonitor_ipv4_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                           guint32 offset, guint16 length, int hf_attr)
{
    guint16 vlan_id = tvb_get_ntohs(tvb, offset);
    const gchar *source_ip = tvb_ip_to_str(pinfo->pool, tvb, offset + 2);
    const gchar *multicast_ip = tvb_ip_to_str(pinfo->pool, tvb, offset + 6);
    guint32 bandwidth = tvb_get_ntohl(tvb, offset + 10);
    const gchar *client_ip = tvb_ip_to_str(pinfo->pool, tvb, offset + 14);
    guint32 time_since_join = tvb_get_ntohl(tvb, offset + 18);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "VLAN ID: %u, Source IP: %s, Multicast destination IP: %s, "
        "Bandwidth estimate: %u bytes/s, Client IP: %s, Time since join: %u seconds",
        vlan_id, source_ip, multicast_ip, bandwidth, client_ip, time_since_join);
}

/* Attribute 6 (IPv6 active group list table): one fixed-format 58-byte
 * entry, same layout as attribute 5 but with 16-byte IPv6 addresses. */
static proto_item *
fmt_multicastsubscribermonitor_ipv6_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                           guint32 offset, guint16 length, int hf_attr)
{
    guint16 vlan_id = tvb_get_ntohs(tvb, offset);
    const gchar *source_ip = tvb_ip6_to_str(pinfo->pool, tvb, offset + 2);
    const gchar *multicast_ip = tvb_ip6_to_str(pinfo->pool, tvb, offset + 18);
    guint32 bandwidth = tvb_get_ntohl(tvb, offset + 34);
    const gchar *client_ip = tvb_ip6_to_str(pinfo->pool, tvb, offset + 38);
    guint32 time_since_join = tvb_get_ntohl(tvb, offset + 54);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "VLAN ID: %u, Source IP: %s, Multicast destination IP: %s, "
        "Bandwidth estimate: %u bytes/s, Client IP: %s, Time since join: %u seconds",
        vlan_id, source_ip, multicast_ip, bandwidth, client_ip, time_since_join);
}

static const omci_attribute_t multicastsubscribermonitor_attrs[16] = {
    { &hf_multicastsubscribermonitor_me_type,                     1, NULL, TRUE },
    { &hf_multicastsubscribermonitor_current_multicast_bandwidth, 4, fmt_multicastsubscribermonitor_bandwidth },
    { &hf_multicastsubscribermonitor_max_join_messages_counter,   4, NULL },
    { &hf_multicastsubscribermonitor_bandwidth_exceeded_counter,  4, NULL },
    { &hf_multicastsubscribermonitor_ipv4_active_group_list_table, 24, fmt_multicastsubscribermonitor_ipv4_table },
    { &hf_multicastsubscribermonitor_ipv6_active_group_list_table, 58, fmt_multicastsubscribermonitor_ipv6_table },
};

const omci_attribute_t *
omci_me_multicastsubscribermonitor_attributes(void)
{
    return multicastsubscribermonitor_attrs;
}

void
omci_me_multicastsubscribermonitor_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_multicastsubscribermonitor_me_type,
          { "ME type", "omci.multicastsubscribermonitor.me_type", FT_UINT8, BASE_DEC,
            VALS(multicastsubscribermonitor_me_type), 0x0, NULL, HFILL } },
        { &hf_multicastsubscribermonitor_current_multicast_bandwidth,
          { "Current multicast bandwidth", "omci.multicastsubscribermonitor.current_multicast_bandwidth",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscribermonitor_max_join_messages_counter,
          { "Max Join messages counter", "omci.multicastsubscribermonitor.max_join_messages_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscribermonitor_bandwidth_exceeded_counter,
          { "Bandwidth exceeded counter", "omci.multicastsubscribermonitor.bandwidth_exceeded_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscribermonitor_ipv4_active_group_list_table,
          { "IPv4 active group list table", "omci.multicastsubscribermonitor.ipv4_active_group_list_table",
            FT_BYTES, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_multicastsubscribermonitor_ipv6_active_group_list_table,
          { "IPv6 active group list table", "omci.multicastsubscribermonitor.ipv6_active_group_list_table",
            FT_BYTES, BASE_NONE, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
