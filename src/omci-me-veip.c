/* omci-me-veip.c
 * Per-attribute dissection for the Virtual Ethernet Interface Point
 * Managed Entity (class 329).
 */

#include "omci-me.h"

void omci_me_veip_register(int proto_omci);
const omci_attribute_t *omci_me_veip_attributes(void);
guint omci_me_veip_resolve_pointer(const guint32 raw_attrs[16],
                                   omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_veip_administrative_state = -1;
static int hf_veip_operational_state = -1;
static int hf_veip_interdomain_name = -1;
static int hf_veip_tcp_udp_pointer = -1;
static int hf_veip_iana_assigned_port = -1;

static const value_string veip_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string veip_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const omci_attribute_t veip_attrs[16] = {
    { &hf_veip_administrative_state, 1,  NULL },
    { &hf_veip_operational_state,    1,  NULL },
    { &hf_veip_interdomain_name,    25,  NULL },
    { &hf_veip_tcp_udp_pointer,      2,  NULL },
    { &hf_veip_iana_assigned_port,  2,  NULL },
};

const omci_attribute_t *
omci_me_veip_attributes(void)
{
    return veip_attrs;
}

void
omci_me_veip_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_veip_administrative_state,
          { "Administrative state", "omci.veip.administrative_state", FT_UINT8, BASE_DEC,
            VALS(veip_administrative_state), 0x0, NULL, HFILL } },
        { &hf_veip_operational_state,
          { "Operational state", "omci.veip.operational_state", FT_UINT8, BASE_DEC,
            VALS(veip_operational_state), 0x0, NULL, HFILL } },
        { &hf_veip_interdomain_name,
          { "Interdomain name", "omci.veip.interdomain_name", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_veip_tcp_udp_pointer,
          { "TCP/UDP pointer", "omci.veip.tcp_udp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_veip_iana_assigned_port,
          { "IANA assigned port", "omci.veip.iana_assigned_port", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 4 (TCP/UDP pointer) -> TCP/UDP Config Data (136). Mirrors
 * omci_tools/internal/omci/me.go's DissectVEIP. */
guint
omci_me_veip_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[3] == OMCI_RAW_UNSET)
        return 0;

    out[0].target_me_class = 136;
    out[0].target_instance = (guint16) raw_attrs[3];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 4;
    return 1;
}
