/* omci-me-macbridgeportdesignationdata.c
 * Per-attribute dissection for the MAC Bridge Port Designation Data
 * Managed Entity (class 48).
 */

#include "omci-me.h"

void omci_me_macbridgeportdesignationdata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportdesignationdata_attributes(void);

static int hf_macbridgeportdesignationdata_designated_bridge_root_cost_port = -1;
static int hf_macbridgeportdesignationdata_port_state = -1;

static const omci_attribute_t macbridgeportdesignationdata_attrs[16] = {
    { &hf_macbridgeportdesignationdata_designated_bridge_root_cost_port, 24, NULL },
    { &hf_macbridgeportdesignationdata_port_state,                       1, NULL },
};

const omci_attribute_t *
omci_me_macbridgeportdesignationdata_attributes(void)
{
    return macbridgeportdesignationdata_attrs;
}

void
omci_me_macbridgeportdesignationdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeportdesignationdata_designated_bridge_root_cost_port,
          { "Designated bridge root cost port", "omci.macbridgeportdesignationdata.designated_bridge_root_cost_port",
            FT_BYTES, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportdesignationdata_port_state,
          { "Port state", "omci.macbridgeportdesignationdata.port_state", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
