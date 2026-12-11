/* omci-me-galtdmprofile.c
 * Per-attribute dissection for the GAL TDM Profile Managed Entity
 * (class 271).
 */

#include "omci-me.h"

void omci_me_galtdmprofile_register(int proto_omci);
const omci_attribute_t *omci_me_galtdmprofile_attributes(void);

static int hf_galtdmprofile_gem_frame_loss_integration_period = -1;

static const omci_attribute_t galtdmprofile_attrs[16] = {
    { &hf_galtdmprofile_gem_frame_loss_integration_period, 2, NULL, TRUE },
};

const omci_attribute_t *
omci_me_galtdmprofile_attributes(void)
{
    return galtdmprofile_attrs;
}

void
omci_me_galtdmprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_galtdmprofile_gem_frame_loss_integration_period,
          { "GEM frame loss integration period", "omci.galtdmprofile.gem_frame_loss_integration_period",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
