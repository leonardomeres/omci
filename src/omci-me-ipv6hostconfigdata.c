/* omci-me-ipv6hostconfigdata.c
 * Per-attribute dissection for the IPv6 Host Config Data
 * Managed Entity (class 347).
 *
 * Note: attributes 9 (Current address table, 24 bytes), 13 (On-link prefix,
 * 17 bytes) and 14 (Current on-link prefix table, 26 bytes) are composite /
 * variable-shape fields, not single fixed-length addresses, so they are
 * shown as raw bytes here rather than forced through a single-address
 * formatter.
 */

#include "omci-me.h"

void omci_me_ipv6hostconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_ipv6hostconfigdata_attributes(void);
guint omci_me_ipv6hostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                  omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_ipv6hostconfigdata_ip_options = -1;
static int hf_ipv6hostconfigdata_mac_address = -1;
static int hf_ipv6hostconfigdata_onu_identifier = -1;
static int hf_ipv6hostconfigdata_ipv6_link_local_address = -1;
static int hf_ipv6hostconfigdata_ipv6_address = -1;
static int hf_ipv6hostconfigdata_default_router = -1;
static int hf_ipv6hostconfigdata_primary_dns = -1;
static int hf_ipv6hostconfigdata_secondary_dns = -1;
static int hf_ipv6hostconfigdata_current_address_table = -1;
static int hf_ipv6hostconfigdata_current_default_router_table = -1;
static int hf_ipv6hostconfigdata_current_dns_table = -1;
static int hf_ipv6hostconfigdata_duid = -1;
static int hf_ipv6hostconfigdata_on_link_prefix = -1;
static int hf_ipv6hostconfigdata_current_on_link_prefix_table = -1;
static int hf_ipv6hostconfigdata_relay_agent_options = -1;

/* Attribute 1 (IP options): bitmask of enabled options. */
static proto_item *
fmt_ipv6hostconfigdata_ip_options(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[256];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sIPv6 stack administrative unlock", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable router solicitation (RS)", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable DHCPv6", len ? ", " : "");
    if (raw & 0x08) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sRespond to pings (ICMPv6 echo replies)", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No options enabled (0x%02X)", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%s (0x%02X)", buf, raw);
}

static const omci_attribute_t ipv6hostconfigdata_attrs[16] = {
    { &hf_ipv6hostconfigdata_ip_options,                    1, fmt_ipv6hostconfigdata_ip_options, TRUE },
    { &hf_ipv6hostconfigdata_mac_address,                   6, NULL, TRUE },
    { &hf_ipv6hostconfigdata_onu_identifier,               25, NULL, TRUE },
    { &hf_ipv6hostconfigdata_ipv6_link_local_address,      16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_ipv6_address,                 16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_default_router,               16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_primary_dns,                  16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_secondary_dns,                16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_current_address_table,        24, NULL, TRUE },
    { &hf_ipv6hostconfigdata_current_default_router_table, 16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_current_dns_table,            16, NULL, TRUE },
    { &hf_ipv6hostconfigdata_duid,                         25, NULL, TRUE },
    { &hf_ipv6hostconfigdata_on_link_prefix,               17, NULL },
    { &hf_ipv6hostconfigdata_current_on_link_prefix_table, 26, NULL },
    { &hf_ipv6hostconfigdata_relay_agent_options,           2, NULL },
};

const omci_attribute_t *
omci_me_ipv6hostconfigdata_attributes(void)
{
    return ipv6hostconfigdata_attrs;
}

void
omci_me_ipv6hostconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ipv6hostconfigdata_ip_options,
          { "IP options", "omci.ipv6hostconfigdata.ip_options", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_mac_address,
          { "MAC address", "omci.ipv6hostconfigdata.mac_address", FT_ETHER, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_onu_identifier,
          { "Onu identifier", "omci.ipv6hostconfigdata.onu_identifier", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_ipv6_link_local_address,
          { "IPv6 link local address", "omci.ipv6hostconfigdata.ipv6_link_local_address", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_ipv6_address,
          { "IPv6 address", "omci.ipv6hostconfigdata.ipv6_address", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_default_router,
          { "Default router", "omci.ipv6hostconfigdata.default_router", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_primary_dns,
          { "Primary DNS", "omci.ipv6hostconfigdata.primary_dns", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_secondary_dns,
          { "Secondary DNS", "omci.ipv6hostconfigdata.secondary_dns", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_current_address_table,
          { "Current address table", "omci.ipv6hostconfigdata.current_address_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_current_default_router_table,
          { "Current default router table", "omci.ipv6hostconfigdata.current_default_router_table",
            FT_IPv6, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_current_dns_table,
          { "Current DNS table", "omci.ipv6hostconfigdata.current_dns_table", FT_IPv6, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_duid,
          { "DHCP unique identifier (DUID)", "omci.ipv6hostconfigdata.duid", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_on_link_prefix,
          { "On-link prefix", "omci.ipv6hostconfigdata.on_link_prefix", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_current_on_link_prefix_table,
          { "Current on-link prefix table", "omci.ipv6hostconfigdata.current_on_link_prefix_table",
            FT_BYTES, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_ipv6hostconfigdata_relay_agent_options,
          { "Relay agent options", "omci.ipv6hostconfigdata.relay_agent_options", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 15 (Relay agent options, a pointer despite the name) -> Large
 * String (157). Mirrors
 * omci_tools/internal/omci/me.go's DissectIPv6HostConfigData. */
guint
omci_me_ipv6hostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                            omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[14] == OMCI_RAW_UNSET)
        return 0;

    out[0].target_me_class = 157;
    out[0].target_instance = (guint16) raw_attrs[14];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 15;
    return 1;
}
