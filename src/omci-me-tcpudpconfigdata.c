/* omci-me-tcpudpconfigdata.c
 * Per-attribute dissection for the TCP/UDP Config Data
 * Managed Entity (class 136).
 */

#include "omci-me.h"
#include <epan/ipproto.h>

void omci_me_tcpudpconfigdata_register(int proto_omci);
guint omci_me_tcpudpconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_tcpudpconfigdata_attributes(void);

static int hf_tcpudpconfigdata_port_id = -1;
static int hf_tcpudpconfigdata_protocol = -1;
static int hf_tcpudpconfigdata_tos_diffserv_field = -1;
static int hf_tcpudpconfigdata_ip_host_pointer = -1;

/* Attribute 2 (Protocol): standard IANA protocol numbers, same table
 * Wireshark's IP dissector uses for the IP protocol field. */
static proto_item *
fmt_tcpudpconfigdata_protocol(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                               guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    return proto_tree_add_uint_format_value(
        tree, hf_attr, tvb, offset, length, raw,
        "%u - %s", raw, val_to_str_ext(raw, &ipproto_val_ext, "Unknown"));
}

static const omci_attribute_t tcpudpconfigdata_attrs[16] = {
    { &hf_tcpudpconfigdata_port_id,          2, NULL, TRUE },
    { &hf_tcpudpconfigdata_protocol,         1, fmt_tcpudpconfigdata_protocol, TRUE },
    { &hf_tcpudpconfigdata_tos_diffserv_field, 1, NULL, TRUE },
    { &hf_tcpudpconfigdata_ip_host_pointer,  2, NULL, TRUE },
};

const omci_attribute_t *
omci_me_tcpudpconfigdata_attributes(void)
{
    return tcpudpconfigdata_attrs;
}

void
omci_me_tcpudpconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_tcpudpconfigdata_port_id,
          { "Port ID", "omci.tcpudpconfigdata.port_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tcpudpconfigdata_protocol,
          { "Protocol", "omci.tcpudpconfigdata.protocol", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tcpudpconfigdata_tos_diffserv_field,
          { "TOS/diffserv field", "omci.tcpudpconfigdata.tos_diffserv_field", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tcpudpconfigdata_ip_host_pointer,
          { "IP host pointer", "omci.tcpudpconfigdata.ip_host_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 4 (IP host pointer) -> IP host config data (134) (upgraded to
 * IPv6 Host Config Data (347) centrally, see
 * omci-relationship.c:retarget_ipv6_host_config()). Mirrors omci_tools'
 * DissectTcpUdpConfigData. */
guint
omci_me_tcpudpconfigdata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[3] == OMCI_RAW_UNSET || omci_pointer_is_null(raw_attrs[3]))
        return 0;

    out[0].target_me_class = 134;
    out[0].target_instance = (guint16) raw_attrs[3];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 4;
    return 1;
}
