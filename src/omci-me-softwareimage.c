/* omci-me-softwareimage.c
 * Per-attribute dissection for the Software Image Managed Entity (class 7).
 */

#include "omci-me.h"

void omci_me_softwareimage_register(int proto_omci);
const omci_attribute_t *omci_me_softwareimage_attributes(void);

static int hf_softwareimage_version = -1;
static int hf_softwareimage_is_committed = -1;
static int hf_softwareimage_is_active = -1;
static int hf_softwareimage_is_valid = -1;
static int hf_softwareimage_product_code = -1;
static int hf_softwareimage_image_hash = -1;

static const value_string softwareimage_is_committed[] = {
    { 0, "Uncommitted" },
    { 1, "Committed" },
    { 0, NULL }
};

static const value_string softwareimage_is_active[] = {
    { 0, "Inactive" },
    { 1, "Active" },
    { 0, NULL }
};

static const value_string softwareimage_is_valid[] = {
    { 0, "Invalid" },
    { 1, "Valid" },
    { 0, NULL }
};

static const omci_attribute_t softwareimage_attrs[16] = {
    { &hf_softwareimage_version,      14, NULL },
    { &hf_softwareimage_is_committed,  1, NULL },
    { &hf_softwareimage_is_active,     1, NULL },
    { &hf_softwareimage_is_valid,      1, NULL },
    { &hf_softwareimage_product_code, 25, NULL },
    { &hf_softwareimage_image_hash,   16, NULL },
};

const omci_attribute_t *
omci_me_softwareimage_attributes(void)
{
    return softwareimage_attrs;
}

void
omci_me_softwareimage_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_softwareimage_version,
          { "Version", "omci.softwareimage.version", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_softwareimage_is_committed,
          { "Is committed", "omci.softwareimage.is_committed", FT_UINT8, BASE_DEC,
            VALS(softwareimage_is_committed), 0x0, NULL, HFILL } },
        { &hf_softwareimage_is_active,
          { "Is active", "omci.softwareimage.is_active", FT_UINT8, BASE_DEC,
            VALS(softwareimage_is_active), 0x0, NULL, HFILL } },
        { &hf_softwareimage_is_valid,
          { "Is valid", "omci.softwareimage.is_valid", FT_UINT8, BASE_DEC,
            VALS(softwareimage_is_valid), 0x0, NULL, HFILL } },
        { &hf_softwareimage_product_code,
          { "Product code", "omci.softwareimage.product_code", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_softwareimage_image_hash,
          { "Image hash", "omci.softwareimage.image_hash", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
