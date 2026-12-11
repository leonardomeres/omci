/* omci-me-gemiwtp.c
 * Per-attribute dissection for the GEM Interworking Termination Point
 * Managed Entity (class 266).
 */

#include "omci-me.h"

void omci_me_gemiwtp_register(int proto_omci);
const omci_attribute_t *omci_me_gemiwtp_attributes(void);

static int hf_gemiwtp_gem_port_network_ctp_connectivity_pointer = -1;
static int hf_gemiwtp_interworking_option = -1;
static int hf_gemiwtp_service_profile_pointer = -1;
static int hf_gemiwtp_interworking_termination_point_pointer = -1;
static int hf_gemiwtp_pptp_counter = -1;
static int hf_gemiwtp_operational_state = -1;
static int hf_gemiwtp_gal_profile_pointer = -1;
static int hf_gemiwtp_gal_loopback_configuration = -1;

static const value_string gemiwtp_interworking_option[] = {
    { 0, "Circuit-emulated TDM" },
    { 1, "MAC bridged LAN" },
    { 2, "Reserved" },
    { 3, "Reserved" },
    { 4, "Video return path" },
    { 5, "IEEE 802.1p mapper" },
    { 6, "Downstream broadcast" },
    { 7, "MPLS PW TDM service" },
    { 0, NULL }
};

static const value_string gemiwtp_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string gemiwtp_gal_loopback[] = {
    { 0, "No loopback" },
    { 1, "Loopback of downstream traffic after GAL" },
    { 0, NULL }
};

static const omci_attribute_t gemiwtp_attrs[16] = {
    { &hf_gemiwtp_gem_port_network_ctp_connectivity_pointer, 2, NULL, TRUE },
    { &hf_gemiwtp_interworking_option,                       1, NULL, TRUE },
    { &hf_gemiwtp_service_profile_pointer,                   2, NULL, TRUE },
    { &hf_gemiwtp_interworking_termination_point_pointer,    2, NULL, TRUE },
    { &hf_gemiwtp_pptp_counter,                              1, NULL },
    { &hf_gemiwtp_operational_state,                         1, NULL },
    { &hf_gemiwtp_gal_profile_pointer,                       2, NULL, TRUE },
    { &hf_gemiwtp_gal_loopback_configuration,                1, NULL },
};

const omci_attribute_t *
omci_me_gemiwtp_attributes(void)
{
    return gemiwtp_attrs;
}

void
omci_me_gemiwtp_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_gemiwtp_gem_port_network_ctp_connectivity_pointer,
          { "GEM port network CTP connectivity pointer", "omci.gemiwtp.gem_port_network_ctp_connectivity_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemiwtp_interworking_option,
          { "Interworking option", "omci.gemiwtp.interworking_option", FT_UINT8, BASE_DEC,
            VALS(gemiwtp_interworking_option), 0x0, NULL, HFILL } },
        { &hf_gemiwtp_service_profile_pointer,
          { "Service profile pointer", "omci.gemiwtp.service_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemiwtp_interworking_termination_point_pointer,
          { "Interworking termination point pointer", "omci.gemiwtp.interworking_termination_point_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemiwtp_pptp_counter,
          { "PPTP counter", "omci.gemiwtp.pptp_counter", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemiwtp_operational_state,
          { "Operational state", "omci.gemiwtp.operational_state", FT_UINT8, BASE_DEC,
            VALS(gemiwtp_operational_state), 0x0, NULL, HFILL } },
        { &hf_gemiwtp_gal_profile_pointer,
          { "GAL profile pointer", "omci.gemiwtp.gal_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemiwtp_gal_loopback_configuration,
          { "GAL loopback configuration", "omci.gemiwtp.gal_loopback_configuration", FT_UINT8, BASE_DEC,
            VALS(gemiwtp_gal_loopback), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
