/* omci-me-galethernetpmhistorydata.c
 * Per-attribute dissection for the GAL Ethernet PM History Data
 * Managed Entity (class 276).
 */

#include "omci-me.h"

void omci_me_galethernetpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_galethernetpmhistorydata_attributes(void);

static int hf_galethernetpmhistorydata_interval_end_time = -1;
static int hf_galethernetpmhistorydata_threshold_data_id = -1;
static int hf_galethernetpmhistorydata_discarded_frames = -1;

static const omci_attribute_t galethernetpmhistorydata_attrs[16] = {
    { &hf_galethernetpmhistorydata_interval_end_time, 1, NULL },
    { &hf_galethernetpmhistorydata_threshold_data_id, 2, NULL, TRUE },
    { &hf_galethernetpmhistorydata_discarded_frames,  4, NULL },
};

const omci_attribute_t *
omci_me_galethernetpmhistorydata_attributes(void)
{
    return galethernetpmhistorydata_attrs;
}

void
omci_me_galethernetpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_galethernetpmhistorydata_interval_end_time,
          { "Interval end time", "omci.galethernetpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galethernetpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.galethernetpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_galethernetpmhistorydata_discarded_frames,
          { "Discarded frames", "omci.galethernetpmhistorydata.discarded_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
