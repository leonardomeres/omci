/* omci-me-callcontrolpmhistorydata.c
 * Per-attribute dissection for the Call Control Performance Monitoring
 * History Data Managed Entity (class 140).
 */

#include "omci-me.h"

void omci_me_callcontrolpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_callcontrolpmhistorydata_attributes(void);
guint omci_me_callcontrolpmhistorydata_resolve_pointer(const guint32 raw_attrs[16],
                                                        omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_callcontrolpmhistorydata_interval_end_time = -1;
static int hf_callcontrolpmhistorydata_threshold_data_1_2_id = -1;
static int hf_callcontrolpmhistorydata_call_setup_failures = -1;
static int hf_callcontrolpmhistorydata_call_setup_timer = -1;
static int hf_callcontrolpmhistorydata_call_terminate_failures = -1;
static int hf_callcontrolpmhistorydata_analog_port_releases = -1;
static int hf_callcontrolpmhistorydata_analog_port_offhook_timer = -1;

static const omci_attribute_t callcontrolpmhistorydata_attrs[16] = {
    { &hf_callcontrolpmhistorydata_interval_end_time,       1, NULL },
    { &hf_callcontrolpmhistorydata_threshold_data_1_2_id,   2, NULL, TRUE },
    { &hf_callcontrolpmhistorydata_call_setup_failures,     4, NULL },
    { &hf_callcontrolpmhistorydata_call_setup_timer,        4, NULL },
    { &hf_callcontrolpmhistorydata_call_terminate_failures, 4, NULL },
    { &hf_callcontrolpmhistorydata_analog_port_releases,    4, NULL },
    { &hf_callcontrolpmhistorydata_analog_port_offhook_timer, 4, NULL },
};

const omci_attribute_t *
omci_me_callcontrolpmhistorydata_attributes(void)
{
    return callcontrolpmhistorydata_attrs;
}

void
omci_me_callcontrolpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_callcontrolpmhistorydata_interval_end_time,
          { "Interval end time", "omci.callcontrolpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_threshold_data_1_2_id,
          { "Threshold data 1/2 ID", "omci.callcontrolpmhistorydata.threshold_data_1_2_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_call_setup_failures,
          { "Call setup failures", "omci.callcontrolpmhistorydata.call_setup_failures", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_call_setup_timer,
          { "Call setup timer", "omci.callcontrolpmhistorydata.call_setup_timer", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_call_terminate_failures,
          { "Call terminate failures", "omci.callcontrolpmhistorydata.call_terminate_failures", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_analog_port_releases,
          { "Analog port releases", "omci.callcontrolpmhistorydata.analog_port_releases", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_callcontrolpmhistorydata_analog_port_offhook_timer,
          { "Analog port off-hook timer", "omci.callcontrolpmhistorydata.analog_port_offhook_timer", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (Threshold data id) -> Threshold Data 1 (273). Mirrors
 * omci_tools' DissectCallControlPmHistoryData. */
guint
omci_me_callcontrolpmhistorydata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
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
