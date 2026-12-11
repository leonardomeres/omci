/* omci-me-ethernetpmhistorydata2.c
 * Per-attribute dissection for the Ethernet PM History Data 2
 * Managed Entity (class 89).
 */

#include "omci-me.h"

void omci_me_ethernetpmhistorydata2_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata2_attributes(void);
guint omci_me_ethernetpmhistorydata2_resolve_pointer(const guint32 raw_attrs[16],
                                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_ethernetpmhistorydata2_interval_end_time = -1;
static int hf_ethernetpmhistorydata2_threshold_data_id = -1;
static int hf_ethernetpmhistorydata2_pppoe_filtered_frame_counter = -1;

static const omci_attribute_t ethernetpmhistorydata2_attrs[16] = {
    { &hf_ethernetpmhistorydata2_interval_end_time,             1, NULL },
    { &hf_ethernetpmhistorydata2_threshold_data_id,             2, NULL, TRUE },
    { &hf_ethernetpmhistorydata2_pppoe_filtered_frame_counter, 4, NULL },
};

const omci_attribute_t *
omci_me_ethernetpmhistorydata2_attributes(void)
{
    return ethernetpmhistorydata2_attrs;
}

void
omci_me_ethernetpmhistorydata2_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetpmhistorydata2_interval_end_time,
          { "Interval end time", "omci.ethernetpmhistorydata2.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata2_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetpmhistorydata2.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata2_pppoe_filtered_frame_counter,
          { "PPPoE filtered frame counter", "omci.ethernetpmhistorydata2.pppoe_filtered_frame_counter",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (Threshold data id) -> Threshold Data 1 (273). Mirrors
 * omci_tools' DissectEthernetPmHistoryData2. */
guint
omci_me_ethernetpmhistorydata2_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[1] == OMCI_RAW_UNSET || omci_pointer_is_null(raw_attrs[1]))
        return 0;

    out[0].target_me_class = 273;
    out[0].target_instance = (guint16) raw_attrs[1];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 2;
    return 1;
}
