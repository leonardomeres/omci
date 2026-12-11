/* omci-me-rtppmhistorydata.c
 * Per-attribute dissection for the RTP Performance Monitoring History
 * Data Managed Entity (class 144).
 */

#include "omci-me.h"

void omci_me_rtppmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_rtppmhistorydata_attributes(void);

static int hf_rtppmhistorydata_interval_end_time = -1;
static int hf_rtppmhistorydata_threshold_data_1_2_id = -1;
static int hf_rtppmhistorydata_rtp_errors = -1;
static int hf_rtppmhistorydata_packet_loss = -1;
static int hf_rtppmhistorydata_maximum_jitter = -1;
static int hf_rtppmhistorydata_maximum_time_between_rtcp_packets = -1;
static int hf_rtppmhistorydata_buffer_underflows = -1;
static int hf_rtppmhistorydata_buffer_overflows = -1;

static const omci_attribute_t rtppmhistorydata_attrs[16] = {
    { &hf_rtppmhistorydata_interval_end_time,                   2, NULL, TRUE },
    { &hf_rtppmhistorydata_threshold_data_1_2_id,                2, NULL, TRUE },
    { &hf_rtppmhistorydata_rtp_errors,                           4, NULL },
    { &hf_rtppmhistorydata_packet_loss,                          4, NULL },
    { &hf_rtppmhistorydata_maximum_jitter,                       4, NULL },
    { &hf_rtppmhistorydata_maximum_time_between_rtcp_packets,    4, NULL },
    { &hf_rtppmhistorydata_buffer_underflows,                    4, NULL },
    { &hf_rtppmhistorydata_buffer_overflows,                     4, NULL },
};

const omci_attribute_t *
omci_me_rtppmhistorydata_attributes(void)
{
    return rtppmhistorydata_attrs;
}

void
omci_me_rtppmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_rtppmhistorydata_interval_end_time,
          { "Interval end time", "omci.rtppmhistorydata.interval_end_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_threshold_data_1_2_id,
          { "Threshold data 1/2 ID", "omci.rtppmhistorydata.threshold_data_1_2_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_rtp_errors,
          { "RTP errors", "omci.rtppmhistorydata.rtp_errors", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_packet_loss,
          { "Packet loss", "omci.rtppmhistorydata.packet_loss", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_maximum_jitter,
          { "Maximum jitter", "omci.rtppmhistorydata.maximum_jitter", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_maximum_time_between_rtcp_packets,
          { "Maximum time between RTCP packets", "omci.rtppmhistorydata.maximum_time_between_rtcp_packets",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_buffer_underflows,
          { "Buffer underflows", "omci.rtppmhistorydata.buffer_underflows", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtppmhistorydata_buffer_overflows,
          { "Buffer overflows", "omci.rtppmhistorydata.buffer_overflows", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
