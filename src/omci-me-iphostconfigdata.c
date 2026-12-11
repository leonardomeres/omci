/* omci-me-iphostconfigdata.c
 * Per-attribute dissection for the IP Host Config Data
 * Managed Entity (class 134).
 */

#include "omci-me.h"

void omci_me_iphostconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_iphostconfigdata_attributes(void);
guint omci_me_iphostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_iphostconfigdata_ip_options = -1;
static int hf_iphostconfigdata_mac_address = -1;
static int hf_iphostconfigdata_ont_identifier = -1;
static int hf_iphostconfigdata_ip_address = -1;
static int hf_iphostconfigdata_mask = -1;
static int hf_iphostconfigdata_gateway = -1;
static int hf_iphostconfigdata_primary_dns = -1;
static int hf_iphostconfigdata_secondary_dns = -1;
static int hf_iphostconfigdata_current_address = -1;
static int hf_iphostconfigdata_current_mask = -1;
static int hf_iphostconfigdata_current_gateway = -1;
static int hf_iphostconfigdata_current_primary_dns = -1;
static int hf_iphostconfigdata_current_secondary_dns = -1;
static int hf_iphostconfigdata_domain_name = -1;
static int hf_iphostconfigdata_host_name = -1;
static int hf_iphostconfigdata_relay_agent_options = -1;

/* Attribute 1 (IP options): bitmask of enabled options. */
static proto_item *
fmt_iphostconfigdata_ip_options(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[256];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable DHCP", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sRespond to pings", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sRespond to traceroute messages", len ? ", " : "");
    if (raw & 0x08) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable IP stack", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No options enabled (0x%02X)", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%s (0x%02X)", buf, raw);
}

static const omci_attribute_t iphostconfigdata_attrs[16] = {
    { &hf_iphostconfigdata_ip_options,            1, fmt_iphostconfigdata_ip_options },
    { &hf_iphostconfigdata_mac_address,           6, NULL },
    { &hf_iphostconfigdata_ont_identifier,       25, NULL },
    { &hf_iphostconfigdata_ip_address,            4, NULL },
    { &hf_iphostconfigdata_mask,                  4, NULL },
    { &hf_iphostconfigdata_gateway,               4, NULL },
    { &hf_iphostconfigdata_primary_dns,           4, NULL },
    { &hf_iphostconfigdata_secondary_dns,         4, NULL },
    { &hf_iphostconfigdata_current_address,       4, NULL },
    { &hf_iphostconfigdata_current_mask,          4, NULL },
    { &hf_iphostconfigdata_current_gateway,       4, NULL },
    { &hf_iphostconfigdata_current_primary_dns,   4, NULL },
    { &hf_iphostconfigdata_current_secondary_dns, 4, NULL },
    { &hf_iphostconfigdata_domain_name,          25, NULL },
    { &hf_iphostconfigdata_host_name,            25, NULL },
    { &hf_iphostconfigdata_relay_agent_options,   2, NULL },
};

const omci_attribute_t *
omci_me_iphostconfigdata_attributes(void)
{
    return iphostconfigdata_attrs;
}

void
omci_me_iphostconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_iphostconfigdata_ip_options,
          { "IP options", "omci.iphostconfigdata.ip_options", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_mac_address,
          { "MAC address", "omci.iphostconfigdata.mac_address", FT_ETHER, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_ont_identifier,
          { "Ont identifier", "omci.iphostconfigdata.ont_identifier", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_ip_address,
          { "IP address", "omci.iphostconfigdata.ip_address", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_mask,
          { "Mask", "omci.iphostconfigdata.mask", FT_IPv4, BASE_NETMASK,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_gateway,
          { "Gateway", "omci.iphostconfigdata.gateway", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_primary_dns,
          { "Primary DNS", "omci.iphostconfigdata.primary_dns", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_secondary_dns,
          { "Secondary DNS", "omci.iphostconfigdata.secondary_dns", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_current_address,
          { "Current address", "omci.iphostconfigdata.current_address", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_current_mask,
          { "Current mask", "omci.iphostconfigdata.current_mask", FT_IPv4, BASE_NETMASK,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_current_gateway,
          { "Current gateway", "omci.iphostconfigdata.current_gateway", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_current_primary_dns,
          { "Current primary DNS", "omci.iphostconfigdata.current_primary_dns", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_current_secondary_dns,
          { "Current secondary DNS", "omci.iphostconfigdata.current_secondary_dns", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_domain_name,
          { "Domain name", "omci.iphostconfigdata.domain_name", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_host_name,
          { "Host name", "omci.iphostconfigdata.host_name", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostconfigdata_relay_agent_options,
          { "Relay agent options", "omci.iphostconfigdata.relay_agent_options", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 16 (Relay agent options, a pointer despite the name) -> Large
 * String (157). Mirrors
 * omci_tools/internal/omci/me.go's DissectIpHostConfigData. */
guint
omci_me_iphostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                          omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[15] == OMCI_RAW_UNSET)
        return 0;

    out[0].target_me_class = 157;
    out[0].target_instance = (guint16) raw_attrs[15];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 16;
    return 1;
}
