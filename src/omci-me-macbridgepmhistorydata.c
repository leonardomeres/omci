/* omci-me-macbridgepmhistorydata.c
 * Per-attribute dissection for the MAC Bridge PM History Data
 * Managed Entity (class 51).
 */

#include "omci-me.h"

void omci_me_macbridgepmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgepmhistorydata_attributes(void);

static int hf_macbridgepmhistorydata_interval_end_time = -1;
static int hf_macbridgepmhistorydata_threshold_data_id = -1;
static int hf_macbridgepmhistorydata_bridge_learning_entry_discard_count = -1;

static const omci_attribute_t macbridgepmhistorydata_attrs[16] = {
    { &hf_macbridgepmhistorydata_interval_end_time,                   1, NULL },
    { &hf_macbridgepmhistorydata_threshold_data_id,                   2, NULL, TRUE },
    { &hf_macbridgepmhistorydata_bridge_learning_entry_discard_count, 4, NULL },
};

const omci_attribute_t *
omci_me_macbridgepmhistorydata_attributes(void)
{
    return macbridgepmhistorydata_attrs;
}

void
omci_me_macbridgepmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgepmhistorydata_interval_end_time,
          { "Interval end time", "omci.macbridgepmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgepmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.macbridgepmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgepmhistorydata_bridge_learning_entry_discard_count,
          { "Bridge learning entry discard count", "omci.macbridgepmhistorydata.bridge_learning_entry_discard_count",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
