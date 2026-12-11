/* omci-me-gemportnetworkctppmhistorydata.c
 * Per-attribute dissection for the GEM Port Network CTP Performance
 * Monitoring History Data Managed Entity (class 341).
 */

#include "omci-me.h"

void omci_me_gemportnetworkctppmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_gemportnetworkctppmhistorydata_attributes(void);

static int hf_gemportnetworkctppmhistorydata_interval_end_time = -1;
static int hf_gemportnetworkctppmhistorydata_threshold_data_12_id = -1;
static int hf_gemportnetworkctppmhistorydata_transmitted_gem_frames = -1;
static int hf_gemportnetworkctppmhistorydata_received_gem_frames = -1;
static int hf_gemportnetworkctppmhistorydata_received_payload_bytes = -1;
static int hf_gemportnetworkctppmhistorydata_transmitted_payload_bytes = -1;
static int hf_gemportnetworkctppmhistorydata_encryption_key_errors = -1;

static const omci_attribute_t gemportnetworkctppmhistorydata_attrs[16] = {
    { &hf_gemportnetworkctppmhistorydata_interval_end_time,       1, NULL },
    { &hf_gemportnetworkctppmhistorydata_threshold_data_12_id,    2, NULL, TRUE },
    { &hf_gemportnetworkctppmhistorydata_transmitted_gem_frames,  4, NULL },
    { &hf_gemportnetworkctppmhistorydata_received_gem_frames,     4, NULL },
    { &hf_gemportnetworkctppmhistorydata_received_payload_bytes,  8, NULL },
    { &hf_gemportnetworkctppmhistorydata_transmitted_payload_bytes, 8, NULL },
    { &hf_gemportnetworkctppmhistorydata_encryption_key_errors,   4, NULL },
};

const omci_attribute_t *
omci_me_gemportnetworkctppmhistorydata_attributes(void)
{
    return gemportnetworkctppmhistorydata_attrs;
}

void
omci_me_gemportnetworkctppmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_gemportnetworkctppmhistorydata_interval_end_time,
          { "Interval end time", "omci.gemportnetworkctppmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_threshold_data_12_id,
          { "Threshold data 1/2 ID", "omci.gemportnetworkctppmhistorydata.threshold_data_12_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_transmitted_gem_frames,
          { "Transmitted GEM frames", "omci.gemportnetworkctppmhistorydata.transmitted_gem_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_received_gem_frames,
          { "Received GEM frames", "omci.gemportnetworkctppmhistorydata.received_gem_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_received_payload_bytes,
          { "Received payload bytes", "omci.gemportnetworkctppmhistorydata.received_payload_bytes", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_transmitted_payload_bytes,
          { "Transmitted payload bytes", "omci.gemportnetworkctppmhistorydata.transmitted_payload_bytes", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctppmhistorydata_encryption_key_errors,
          { "Encryption key errors", "omci.gemportnetworkctppmhistorydata.encryption_key_errors", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
