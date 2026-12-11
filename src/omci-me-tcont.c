/* omci-me-tcont.c
 * Per-attribute dissection for the T-CONT Managed Entity (class 262).
 */

#include "omci-me.h"

void omci_me_tcont_register(int proto_omci);
const omci_attribute_t *omci_me_tcont_attributes(void);

static int hf_tcont_alloc_id = -1;
static int hf_tcont_deprecated = -1;
static int hf_tcont_policy = -1;

static const value_string tcont_policy[] = {
    { 0, "Null" },
    { 1, "Strict priority" },
    { 2, "WRR - Weighted round robin" },
    { 0, NULL }
};

static const omci_attribute_t tcont_attrs[16] = {
    { &hf_tcont_alloc_id,   2, NULL },
    { &hf_tcont_deprecated, 1, NULL },
    { &hf_tcont_policy,     1, NULL },
};

const omci_attribute_t *
omci_me_tcont_attributes(void)
{
    return tcont_attrs;
}

void
omci_me_tcont_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_tcont_alloc_id,
          { "Alloc-id", "omci.tcont.alloc_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tcont_deprecated,
          { "Deprecated", "omci.tcont.deprecated", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tcont_policy,
          { "Policy", "omci.tcont.policy", FT_UINT8, BASE_DEC,
            VALS(tcont_policy), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
