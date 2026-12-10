/* omci-me-ontdata.c
 * Per-attribute dissection for the ONT Data Managed Entity (class 2).
 */

#include "omci-me.h"

void omci_me_ontdata_register(int proto_omci);
const omci_attribute_t *omci_me_ontdata_attributes(void);

static int hf_ontdata_mib_data_sync = -1;

static const omci_attribute_t ontdata_attrs[16] = {
    { &hf_ontdata_mib_data_sync, 1, NULL },
};

const omci_attribute_t *
omci_me_ontdata_attributes(void)
{
    return ontdata_attrs;
}

void
omci_me_ontdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ontdata_mib_data_sync,
          { "MIB Data Sync", "omci.ontdata.mib_data_sync", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
