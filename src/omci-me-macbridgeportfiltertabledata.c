/* omci-me-macbridgeportfiltertabledata.c
 * Per-attribute dissection for the MAC Bridge Port Filter Table Data
 * Managed Entity (class 49).
 */

#include "omci-me.h"

void omci_me_macbridgeportfiltertabledata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportfiltertabledata_attributes(void);

static int hf_macbridgeportfiltertabledata_mac_filter_table = -1;

static const omci_attribute_t macbridgeportfiltertabledata_attrs[16] = {
    { &hf_macbridgeportfiltertabledata_mac_filter_table, 8, NULL },
};

const omci_attribute_t *
omci_me_macbridgeportfiltertabledata_attributes(void)
{
    return macbridgeportfiltertabledata_attrs;
}

void
omci_me_macbridgeportfiltertabledata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeportfiltertabledata_mac_filter_table,
          { "MAC filter table", "omci.macbridgeportfiltertabledata.mac_filter_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
