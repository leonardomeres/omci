/* omci-me-ethernetpmhistorydata.c
 * Per-attribute dissection for the Ethernet PM History Data Managed Entity
 * (class 24).
 */

#include "omci-me.h"

void omci_me_ethernetpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata_attributes(void);

static int hf_ethernetpmhistorydata_interval_end_time = -1;
static int hf_ethernetpmhistorydata_threshold_data_id = -1;
static int hf_ethernetpmhistorydata_fcs_errors = -1;
static int hf_ethernetpmhistorydata_excessive_collision_counter = -1;
static int hf_ethernetpmhistorydata_late_collision_counter = -1;
static int hf_ethernetpmhistorydata_frames_too_long = -1;
static int hf_ethernetpmhistorydata_buffer_overflows_on_receive = -1;
static int hf_ethernetpmhistorydata_buffer_overflows_on_transmit = -1;
static int hf_ethernetpmhistorydata_single_collision_frame_counter = -1;
static int hf_ethernetpmhistorydata_multiple_collisions_frame_counter = -1;
static int hf_ethernetpmhistorydata_sqe_counter = -1;
static int hf_ethernetpmhistorydata_deferred_transmission_counter = -1;
static int hf_ethernetpmhistorydata_internal_mac_transmit_error_counter = -1;
static int hf_ethernetpmhistorydata_carrier_sense_error_counter = -1;
static int hf_ethernetpmhistorydata_alignment_error_counter = -1;
static int hf_ethernetpmhistorydata_internal_mac_receive_error_counter = -1;

static const omci_attribute_t ethernetpmhistorydata_attrs[16] = {
    { &hf_ethernetpmhistorydata_interval_end_time,                  1, NULL },
    { &hf_ethernetpmhistorydata_threshold_data_id,                  2, NULL, TRUE },
    { &hf_ethernetpmhistorydata_fcs_errors,                         4, NULL },
    { &hf_ethernetpmhistorydata_excessive_collision_counter,        4, NULL },
    { &hf_ethernetpmhistorydata_late_collision_counter,             4, NULL },
    { &hf_ethernetpmhistorydata_frames_too_long,                    4, NULL },
    { &hf_ethernetpmhistorydata_buffer_overflows_on_receive,        4, NULL },
    { &hf_ethernetpmhistorydata_buffer_overflows_on_transmit,       4, NULL },
    { &hf_ethernetpmhistorydata_single_collision_frame_counter,     4, NULL },
    { &hf_ethernetpmhistorydata_multiple_collisions_frame_counter,  4, NULL },
    { &hf_ethernetpmhistorydata_sqe_counter,                        4, NULL },
    { &hf_ethernetpmhistorydata_deferred_transmission_counter,      4, NULL },
    { &hf_ethernetpmhistorydata_internal_mac_transmit_error_counter, 4, NULL },
    { &hf_ethernetpmhistorydata_carrier_sense_error_counter,        4, NULL },
    { &hf_ethernetpmhistorydata_alignment_error_counter,            4, NULL },
    { &hf_ethernetpmhistorydata_internal_mac_receive_error_counter, 4, NULL },
};

const omci_attribute_t *
omci_me_ethernetpmhistorydata_attributes(void)
{
    return ethernetpmhistorydata_attrs;
}

void
omci_me_ethernetpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetpmhistorydata_interval_end_time,
          { "Interval end time", "omci.ethernetpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_fcs_errors,
          { "FCS errors (Drop events)", "omci.ethernetpmhistorydata.fcs_errors", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_excessive_collision_counter,
          { "Excessive collision counter", "omci.ethernetpmhistorydata.excessive_collision_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_late_collision_counter,
          { "Late collision counter", "omci.ethernetpmhistorydata.late_collision_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_frames_too_long,
          { "Frames too long", "omci.ethernetpmhistorydata.frames_too_long", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_buffer_overflows_on_receive,
          { "Buffer overflows on receive", "omci.ethernetpmhistorydata.buffer_overflows_on_receive", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_buffer_overflows_on_transmit,
          { "Buffer overflows on transmit", "omci.ethernetpmhistorydata.buffer_overflows_on_transmit", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_single_collision_frame_counter,
          { "Single collision frame counter", "omci.ethernetpmhistorydata.single_collision_frame_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_multiple_collisions_frame_counter,
          { "Multiple collisions frame counter", "omci.ethernetpmhistorydata.multiple_collisions_frame_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_sqe_counter,
          { "SQE counter", "omci.ethernetpmhistorydata.sqe_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_deferred_transmission_counter,
          { "Deferred transmission counter", "omci.ethernetpmhistorydata.deferred_transmission_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_internal_mac_transmit_error_counter,
          { "Internal MAC transmit error counter", "omci.ethernetpmhistorydata.internal_mac_transmit_error_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_carrier_sense_error_counter,
          { "Carrier sense error counter", "omci.ethernetpmhistorydata.carrier_sense_error_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_alignment_error_counter,
          { "Alignment error counter", "omci.ethernetpmhistorydata.alignment_error_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata_internal_mac_receive_error_counter,
          { "Internal MAC receive error counter", "omci.ethernetpmhistorydata.internal_mac_receive_error_counter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
