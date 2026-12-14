/* omci-me-gemiwtp.c
 * Per-attribute dissection for the GEM Interworking Termination Point
 * Managed Entity (class 266).
 */

#include "omci-me.h"

void omci_me_gemiwtp_register(int proto_omci);
const omci_attribute_t *omci_me_gemiwtp_attributes(void);
guint omci_me_gemiwtp_resolve_pointer(const guint32 raw_attrs[16],
                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

/* Used by omci-svg.c's add_special_content to show the same decoded
 * Interworking option text the Wireshark tree shows via
 * hf_gemiwtp_interworking_option's value_string, without exposing that
 * static table itself. "?" for an unset or out-of-range raw value. */
const char *omci_me_gemiwtp_interworking_option_str(guint32 raw);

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

const char *
omci_me_gemiwtp_interworking_option_str(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return "?";
    return val_to_str_const((guint8) raw, gemiwtp_interworking_option, "?");
}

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

/* Attribute 1 (GEM Port Network CTP connectivity pointer) -> GEM Port
 * Network CTP (268); attribute 3 (Service profile pointer), when
 * attribute 2 (Interworking option) isn't "MAC bridged LAN" -> whichever
 * class attribute 2 names; attribute 7 (GAL profile pointer) -> GAL
 * Ethernet Profile (272). Mirrors
 * omci_tools/internal/omci/me.go's DissectGemIWTP. */
guint
omci_me_gemiwtp_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    static const struct {
        guint8 option;
        guint16 me_class;
    } option_map[] = {
        { 0, 21  }, /* Circuit-emulated TDM */
        { 4, 128 }, /* Video return path */
        { 5, 130 }, /* 802.1p mapper */
        { 7, 21  }, /* MPLS PW TDM service */
    };
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 268;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }

    if (raw_attrs[1] != OMCI_RAW_UNSET && raw_attrs[2] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        guint8 option = (guint8) raw_attrs[1];

        if (option != 1 /* MAC bridged LAN: no pointer */) {
            guint i;

            for (i = 0; i < G_N_ELEMENTS(option_map); i++) {
                if (option_map[i].option == option) {
                    out[n].target_me_class = option_map[i].me_class;
                    out[n].target_instance = (guint16) raw_attrs[2];
                    out[n].explicit_pointer = TRUE;
                    out[n].direction = OMCI_PTR_DIR_NONE;
                    out[n].source_attr = 3;
                    n++;
                    break;
                }
            }
        }
    }

    if (raw_attrs[6] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 272;
        out[n].target_instance = (guint16) raw_attrs[6];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 7;
        n++;
    }

    return n;
}
