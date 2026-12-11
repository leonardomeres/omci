/* omci-me-macbridgeportpmhistorydata.c
 * Per-attribute dissection for the MAC Bridge Port PM History Data
 * Managed Entity (class 52).
 */

#include "omci-me.h"

void omci_me_macbridgeportpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportpmhistorydata_attributes(void);

static int hf_macbridgeportpmhistorydata_interval_end_time = -1;
static int hf_macbridgeportpmhistorydata_threshold_data_id = -1;
static int hf_macbridgeportpmhistorydata_forwarded_frame_counter = -1;
static int hf_macbridgeportpmhistorydata_delay_exceeded_discard_counter = -1;
static int hf_macbridgeportpmhistorydata_mtu_exceeded_discard_counter = -1;
static int hf_macbridgeportpmhistorydata_received_frame_counter = -1;
static int hf_macbridgeportpmhistorydata_received_and_discarded_counter = -1;

static const omci_attribute_t macbridgeportpmhistorydata_attrs[16] = {
    { &hf_macbridgeportpmhistorydata_interval_end_time,              1, NULL },
    { &hf_macbridgeportpmhistorydata_threshold_data_id,              2, NULL, TRUE },
    { &hf_macbridgeportpmhistorydata_forwarded_frame_counter,        4, NULL },
    { &hf_macbridgeportpmhistorydata_delay_exceeded_discard_counter, 4, NULL },
    { &hf_macbridgeportpmhistorydata_mtu_exceeded_discard_counter,   4, NULL },
    { &hf_macbridgeportpmhistorydata_received_frame_counter,         4, NULL },
    { &hf_macbridgeportpmhistorydata_received_and_discarded_counter, 4, NULL },
};

const omci_attribute_t *
omci_me_macbridgeportpmhistorydata_attributes(void)
{
    return macbridgeportpmhistorydata_attrs;
}

void
omci_me_macbridgeportpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeportpmhistorydata_interval_end_time,
          { "Interval end time", "omci.macbridgeportpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.macbridgeportpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_forwarded_frame_counter,
          { "Forwarded frame counter", "omci.macbridgeportpmhistorydata.forwarded_frame_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_delay_exceeded_discard_counter,
          { "Delay exceeded discard counter", "omci.macbridgeportpmhistorydata.delay_exceeded_discard_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_mtu_exceeded_discard_counter,
          { "MTU exceeded discard counter", "omci.macbridgeportpmhistorydata.mtu_exceeded_discard_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_received_frame_counter,
          { "Received frame counter", "omci.macbridgeportpmhistorydata.received_frame_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportpmhistorydata_received_and_discarded_counter,
          { "Received and discarded counter", "omci.macbridgeportpmhistorydata.received_and_discarded_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
