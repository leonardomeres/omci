/* omci-me-sipagentconfigdata.c
 * Per-attribute dissection for the SIP Agent Config Data
 * Managed Entity (class 150).
 */

#include "omci-me.h"
#include <epan/to_str.h>

void omci_me_sipagentconfigdata_register(int proto_omci);
guint omci_me_sipagentconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                  omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_sipagentconfigdata_attributes(void);

static int hf_sipagentconfigdata_proxy_server_address_pointer = -1;
static int hf_sipagentconfigdata_outbound_proxy_address_pointer = -1;
static int hf_sipagentconfigdata_primary_sip_dns = -1;
static int hf_sipagentconfigdata_secondary_sip_dns = -1;
static int hf_sipagentconfigdata_tcp_udp_pointer = -1;
static int hf_sipagentconfigdata_sip_reg_exp_time = -1;
static int hf_sipagentconfigdata_sip_rereg_head_start_time = -1;
static int hf_sipagentconfigdata_host_part_uri = -1;
static int hf_sipagentconfigdata_sip_status = -1;
static int hf_sipagentconfigdata_sip_registrar = -1;
static int hf_sipagentconfigdata_softswitch = -1;
static int hf_sipagentconfigdata_sip_response_table = -1;
static int hf_sipagentconfigdata_sip_option_transmit_control = -1;
static int hf_sipagentconfigdata_sip_uri_format = -1;
static int hf_sipagentconfigdata_redundant_sip_agent_pointer = -1;

static const value_string sipagentconfigdata_sip_status[] = {
    { 0, "Ok/initial" },
    { 1, "Connected" },
    { 2, "Failed - ICMP error" },
    { 3, "Failed - Malformed response" },
    { 4, "Failed - Inadequate info response" },
    { 5, "Failed - Timeout" },
    { 6, "Redundant, offline" },
    { 0, NULL }
};

static const value_string sipagentconfigdata_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string sipagentconfigdata_sip_uri_format[] = {
    { 0, "TEL URIs" },
    { 1, "SIP URIs" },
    { 0, NULL }
};

/* Attributes 3/4 (Primary/Secondary SIP DNS): 0 = use IP host config data DNS. */
static proto_item *
fmt_sipagentconfigdata_sip_dns(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_bytes_format_value(tree, hf_attr, tvb, offset, length, NULL,
                                                   "Use DNS from Ip Host Config Data");
    }
    return proto_tree_add_bytes_format_value(tree, hf_attr, tvb, offset, length, NULL,
                                               "%s", tvb_ip_to_str(pinfo->pool, tvb, offset));
}

/* Attributes 6/7 (SIP reg exp time / rereg head start time): seconds. */
static proto_item *
fmt_sipagentconfigdata_reg_exp_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                     guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(
            tree, hf_attr, tvb, offset, length, raw,
            "0. Do not add an expiration time to the registration requests and do not perform re-registration");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u seconds", raw);
}

static proto_item *
fmt_sipagentconfigdata_seconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u seconds", raw);
}

/* Attribute 8 (Host part URI): 0xFFFF = use current IP host config address. */
static proto_item *
fmt_sipagentconfigdata_host_part_uri(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(
            tree, hf_attr, tvb, offset, length, raw,
            "%u. Null Pointer indicates that the current address in the IP host config ME is to be used", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 12 (SIP response table): one fixed-format 5-byte entry. */
static proto_item *
fmt_sipagentconfigdata_sip_response_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    guint16 response_code = tvb_get_ntohs(tvb, offset);
    guint8 tone = tvb_get_guint8(tvb, offset + 2);
    guint16 text_pointer = tvb_get_ntohs(tvb, offset + 3);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "SIP Code: %u, Tone: %u, Text Pointer: %u", response_code, tone, text_pointer);
}

/* Attribute 15 (Redundant SIP agent pointer): null/self-pointer sentinels. */
static proto_item *
fmt_sipagentconfigdata_redundant_sip_agent_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                     guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0x0000) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No Redundant Instance. Points to itself");
    }
    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "%u. Null Pointer", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t sipagentconfigdata_attrs[16] = {
    { &hf_sipagentconfigdata_proxy_server_address_pointer,   2, NULL, TRUE },
    { &hf_sipagentconfigdata_outbound_proxy_address_pointer, 2, NULL, TRUE },
    { &hf_sipagentconfigdata_primary_sip_dns,                4, fmt_sipagentconfigdata_sip_dns, TRUE },
    { &hf_sipagentconfigdata_secondary_sip_dns,               4, fmt_sipagentconfigdata_sip_dns, TRUE },
    { &hf_sipagentconfigdata_tcp_udp_pointer,                 2, NULL },
    { &hf_sipagentconfigdata_sip_reg_exp_time,                4, fmt_sipagentconfigdata_reg_exp_time },
    { &hf_sipagentconfigdata_sip_rereg_head_start_time,       4, fmt_sipagentconfigdata_seconds },
    { &hf_sipagentconfigdata_host_part_uri,                   2, fmt_sipagentconfigdata_host_part_uri, TRUE },
    { &hf_sipagentconfigdata_sip_status,                      1, NULL },
    { &hf_sipagentconfigdata_sip_registrar,                   2, NULL, TRUE },
    { &hf_sipagentconfigdata_softswitch,                      4, NULL, TRUE },
    { &hf_sipagentconfigdata_sip_response_table,              5, fmt_sipagentconfigdata_sip_response_table },
    { &hf_sipagentconfigdata_sip_option_transmit_control,     1, NULL, TRUE },
    { &hf_sipagentconfigdata_sip_uri_format,                  1, NULL, TRUE },
    { &hf_sipagentconfigdata_redundant_sip_agent_pointer,     2, fmt_sipagentconfigdata_redundant_sip_agent_pointer, TRUE },
};

const omci_attribute_t *
omci_me_sipagentconfigdata_attributes(void)
{
    return sipagentconfigdata_attrs;
}

void
omci_me_sipagentconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_sipagentconfigdata_proxy_server_address_pointer,
          { "Proxy server address pointer", "omci.sipagentconfigdata.proxy_server_address_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_outbound_proxy_address_pointer,
          { "Outbound proxy address pointer", "omci.sipagentconfigdata.outbound_proxy_address_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_primary_sip_dns,
          { "Primary SIP DNS", "omci.sipagentconfigdata.primary_sip_dns", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_secondary_sip_dns,
          { "Secondary SIP DNS", "omci.sipagentconfigdata.secondary_sip_dns", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_tcp_udp_pointer,
          { "TCP/UDP pointer", "omci.sipagentconfigdata.tcp_udp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_reg_exp_time,
          { "SIP reg exp time", "omci.sipagentconfigdata.sip_reg_exp_time", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_rereg_head_start_time,
          { "SIP rereg head start time", "omci.sipagentconfigdata.sip_rereg_head_start_time",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_host_part_uri,
          { "Host part URI", "omci.sipagentconfigdata.host_part_uri", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_status,
          { "SIP status", "omci.sipagentconfigdata.sip_status", FT_UINT8, BASE_DEC,
            VALS(sipagentconfigdata_sip_status), 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_registrar,
          { "SIP registrar", "omci.sipagentconfigdata.sip_registrar", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_softswitch,
          { "Softswitch", "omci.sipagentconfigdata.softswitch", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_response_table,
          { "SIP response table", "omci.sipagentconfigdata.sip_response_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_option_transmit_control,
          { "SIP option transmit control", "omci.sipagentconfigdata.sip_option_transmit_control",
            FT_UINT8, BASE_DEC, VALS(sipagentconfigdata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_sip_uri_format,
          { "SIP URI format", "omci.sipagentconfigdata.sip_uri_format", FT_UINT8, BASE_DEC,
            VALS(sipagentconfigdata_sip_uri_format), 0x0, NULL, HFILL } },
        { &hf_sipagentconfigdata_redundant_sip_agent_pointer,
          { "Redundant SIP agent pointer", "omci.sipagentconfigdata.redundant_sip_agent_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (Proxy server address pointer) -> Large string (157);
 * attribute 2 (Registrar) -> Large string (157); attribute 5 (Outbound
 * proxy) -> TCP/UDP config data (136); attribute 8 (Mediation role
 * details) -> Large string (157); attribute 10 (Call-logging-server
 * pointer) -> Network address (137); attribute 15 (Redundant SIP agent
 * pointer) -> SIP agent config data (150, i.e. itself). Mirrors
 * omci_tools' DissectSipAgentConfigData. */
guint
omci_me_sipagentconfigdata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[0])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }
    if (raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[1])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    if (raw_attrs[4] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[4])) {
        out[n].target_me_class = 136;
        out[n].target_instance = (guint16) raw_attrs[4];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 5;
        n++;
    }
    if (raw_attrs[7] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[7])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[7];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 8;
        n++;
    }
    if (raw_attrs[9] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[9])) {
        out[n].target_me_class = 137;
        out[n].target_instance = (guint16) raw_attrs[9];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 10;
        n++;
    }
    if (raw_attrs[14] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[14])) {
        out[n].target_me_class = 150;
        out[n].target_instance = (guint16) raw_attrs[14];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 15;
        n++;
    }
    return n;
}
