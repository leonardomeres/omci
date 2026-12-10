/* omci-me-pptpvideouni.c
 * Per-attribute dissection for the PPTP Video UNI Managed Entity (class 82).
 */

#include "omci-me.h"

void omci_me_pptpvideouni_register(int proto_omci);
const omci_attribute_t *omci_me_pptpvideouni_attributes(void);

static int hf_pptpvideouni_administrative_state = -1;
static int hf_pptpvideouni_operational_state = -1;
static int hf_pptpvideouni_arc = -1;
static int hf_pptpvideouni_arc_interval = -1;
static int hf_pptpvideouni_power_control = -1;

static const value_string pptpvideouni_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string pptpvideouni_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string pptpvideouni_arc_option[] = {
    { 0, "No autonomous alarm-reporting" },
    { 1, "Autonomous alarm-reporting" },
    { 0, NULL }
};

static const value_string pptpvideouni_power_control[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const omci_attribute_t pptpvideouni_attrs[16] = {
    { &hf_pptpvideouni_administrative_state, 1, NULL },
    { &hf_pptpvideouni_operational_state,    1, NULL },
    { &hf_pptpvideouni_arc,                  1, NULL },
    { &hf_pptpvideouni_arc_interval,         1, NULL },
    { &hf_pptpvideouni_power_control,        1, NULL },
};

const omci_attribute_t *
omci_me_pptpvideouni_attributes(void)
{
    return pptpvideouni_attrs;
}

void
omci_me_pptpvideouni_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_pptpvideouni_administrative_state,
          { "Administrative state", "omci.pptpvideouni.administrative_state", FT_UINT8, BASE_DEC,
            VALS(pptpvideouni_administrative_state), 0x0, NULL, HFILL } },
        { &hf_pptpvideouni_operational_state,
          { "Operational state", "omci.pptpvideouni.operational_state", FT_UINT8, BASE_DEC,
            VALS(pptpvideouni_operational_state), 0x0, NULL, HFILL } },
        { &hf_pptpvideouni_arc,
          { "ARC", "omci.pptpvideouni.arc", FT_UINT8, BASE_DEC,
            VALS(pptpvideouni_arc_option), 0x0, NULL, HFILL } },
        { &hf_pptpvideouni_arc_interval,
          { "ARC interval", "omci.pptpvideouni.arc_interval", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpvideouni_power_control,
          { "Power control", "omci.pptpvideouni.power_control", FT_UINT8, BASE_DEC,
            VALS(pptpvideouni_power_control), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
