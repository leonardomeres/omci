/* omci-me-ethernetpmhistorydata4.c
 * Per-attribute dissection for the Ethernet PM History Data 4
 * Managed Entity (class 255).
 */

#include "omci-me.h"

void omci_me_ethernetpmhistorydata4_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata4_attributes(void);

static int hf_ethernetpmhistorydata4_interval_end_time = -1;
static int hf_ethernetpmhistorydata4_threshold_data_id = -1;
static int hf_ethernetpmhistorydata4_association_type = -1;
static int hf_ethernetpmhistorydata4_transmitted_traffic = -1;
static int hf_ethernetpmhistorydata4_received_traffic = -1;
static int hf_ethernetpmhistorydata4_transmitted_rate = -1;
static int hf_ethernetpmhistorydata4_received_rate = -1;
static int hf_ethernetpmhistorydata4_transmitted_octets = -1;
static int hf_ethernetpmhistorydata4_received_octets = -1;
static int hf_ethernetpmhistorydata4_transmitted_discarded_counter = -1;
static int hf_ethernetpmhistorydata4_received_discarded_counter = -1;
static int hf_ethernetpmhistorydata4_transmitted_error_counter = -1;
static int hf_ethernetpmhistorydata4_received_error_counter = -1;

static const omci_attribute_t ethernetpmhistorydata4_attrs[16] = {
    { &hf_ethernetpmhistorydata4_interval_end_time,              1, NULL },
    { &hf_ethernetpmhistorydata4_threshold_data_id,              2, NULL, TRUE },
    { &hf_ethernetpmhistorydata4_association_type,               1, NULL, TRUE },
    { &hf_ethernetpmhistorydata4_transmitted_traffic,            4, NULL },
    { &hf_ethernetpmhistorydata4_received_traffic,               4, NULL },
    { &hf_ethernetpmhistorydata4_transmitted_rate,                4, NULL },
    { &hf_ethernetpmhistorydata4_received_rate,                   4, NULL },
    { &hf_ethernetpmhistorydata4_transmitted_octets,              4, NULL },
    { &hf_ethernetpmhistorydata4_received_octets,                 4, NULL },
    { &hf_ethernetpmhistorydata4_transmitted_discarded_counter,   4, NULL },
    { &hf_ethernetpmhistorydata4_received_discarded_counter,      4, NULL },
    { &hf_ethernetpmhistorydata4_transmitted_error_counter,       4, NULL },
    { &hf_ethernetpmhistorydata4_received_error_counter,          4, NULL },
};

const omci_attribute_t *
omci_me_ethernetpmhistorydata4_attributes(void)
{
    return ethernetpmhistorydata4_attrs;
}

void
omci_me_ethernetpmhistorydata4_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetpmhistorydata4_interval_end_time,
          { "Interval end time", "omci.ethernetpmhistorydata4.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetpmhistorydata4.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_association_type,
          { "Association type", "omci.ethernetpmhistorydata4.association_type", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_transmitted_traffic,
          { "Transmitted traffic", "omci.ethernetpmhistorydata4.transmitted_traffic", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_received_traffic,
          { "Received traffic", "omci.ethernetpmhistorydata4.received_traffic", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_transmitted_rate,
          { "Transmitted rate", "omci.ethernetpmhistorydata4.transmitted_rate", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_received_rate,
          { "Received rate", "omci.ethernetpmhistorydata4.received_rate", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_transmitted_octets,
          { "Transmitted octets", "omci.ethernetpmhistorydata4.transmitted_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_received_octets,
          { "Received octets", "omci.ethernetpmhistorydata4.received_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_transmitted_discarded_counter,
          { "Transmitted discarded counter", "omci.ethernetpmhistorydata4.transmitted_discarded_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_received_discarded_counter,
          { "Received discarded counter", "omci.ethernetpmhistorydata4.received_discarded_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_transmitted_error_counter,
          { "Transmitted error counter", "omci.ethernetpmhistorydata4.transmitted_error_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata4_received_error_counter,
          { "Received error counter", "omci.ethernetpmhistorydata4.received_error_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
