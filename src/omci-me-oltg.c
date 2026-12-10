/* omci-me-oltg.c
 * Per-attribute dissection for the OLT-G Managed Entity (class 131).
 */

#include "omci-me.h"

void omci_me_oltg_register(int proto_omci);
const omci_attribute_t *omci_me_oltg_attributes(void);

static int hf_oltg_olt_vendor_id = -1;
static int hf_oltg_equipment_id = -1;
static int hf_oltg_version = -1;
static int hf_oltg_time_of_day_information = -1;

static const omci_attribute_t oltg_attrs[16] = {
    { &hf_oltg_olt_vendor_id,            4, NULL },
    { &hf_oltg_equipment_id,            20, NULL },
    { &hf_oltg_version,                 14, NULL },
    { &hf_oltg_time_of_day_information, 14, NULL },
};

const omci_attribute_t *
omci_me_oltg_attributes(void)
{
    return oltg_attrs;
}

void
omci_me_oltg_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_oltg_olt_vendor_id,
          { "OLT vendor id", "omci.oltg.olt_vendor_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_oltg_equipment_id,
          { "Equipment id", "omci.oltg.equipment_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_oltg_version,
          { "OLT version", "omci.oltg.version", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_oltg_time_of_day_information,
          { "Time of day information", "omci.oltg.time_of_day_information", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
