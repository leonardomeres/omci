/* omci-me-equipmentextensionpackage.c
 * Per-attribute dissection for the Equipment Extension Package
 * Managed Entity (class 160).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so attributes are plain, matching Go's generic fallback.
 */

#include "omci-me.h"

void omci_me_equipmentextensionpackage_register(int proto_omci);
const omci_attribute_t *omci_me_equipmentextensionpackage_attributes(void);

static int hf_equipmentextensionpackage_environmental_sense = -1;
static int hf_equipmentextensionpackage_contact_closure_output = -1;

static const omci_attribute_t equipmentextensionpackage_attrs[16] = {
    { &hf_equipmentextensionpackage_environmental_sense,    2, NULL },
    { &hf_equipmentextensionpackage_contact_closure_output, 2, NULL },
};

const omci_attribute_t *
omci_me_equipmentextensionpackage_attributes(void)
{
    return equipmentextensionpackage_attrs;
}

void
omci_me_equipmentextensionpackage_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_equipmentextensionpackage_environmental_sense,
          { "Environmental sense", "omci.equipmentextensionpackage.environmental_sense",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_equipmentextensionpackage_contact_closure_output,
          { "Contact closure output", "omci.equipmentextensionpackage.contact_closure_output",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
