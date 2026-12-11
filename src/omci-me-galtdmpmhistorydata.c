/* omci-me-galtdmpmhistorydata.c
 * Per-attribute dissection for the GAL TDM PM History Data Managed Entity
 * (class 275).
 */

#include "omci-me.h"

void omci_me_galtdmpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_galtdmpmhistorydata_attributes(void);

static int hf_galtdmpmhistorydata_interval_end_time = -1;
static int hf_galtdmpmhistorydata_threshold_data_id = -1;
static int hf_galtdmpmhistorydata_gem_frame_loss = -1;
static int hf_galtdmpmhistorydata_buffer_underflows = -1;
static int hf_galtdmpmhistorydata_buffer_overflows = -1;

static const omci_attribute_t galtdmpmhistorydata_attrs[16] = {
    { &hf_galtdmpmhistorydata_interval_end_time, 1, NULL },
    { &hf_galtdmpmhistorydata_threshold_data_id, 2, NULL, TRUE },
    { &hf_galtdmpmhistorydata_gem_frame_loss,    4, NULL },
    { &hf_galtdmpmhistorydata_buffer_underflows, 4, NULL },
    { &hf_galtdmpmhistorydata_buffer_overflows,  4, NULL },
};

const omci_attribute_t *
omci_me_galtdmpmhistorydata_attributes(void)
{
    return galtdmpmhistorydata_attrs;
}

void
omci_me_galtdmpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_galtdmpmhistorydata_interval_end_time,
          { "Interval end time", "omci.galtdmpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galtdmpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.galtdmpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galtdmpmhistorydata_gem_frame_loss,
          { "GEM frame loss", "omci.galtdmpmhistorydata.gem_frame_loss", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galtdmpmhistorydata_buffer_underflows,
          { "Buffer underflows", "omci.galtdmpmhistorydata.buffer_underflows", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galtdmpmhistorydata_buffer_overflows,
          { "Buffer overflows", "omci.galtdmpmhistorydata.buffer_overflows", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
