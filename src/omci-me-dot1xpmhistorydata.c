/* omci-me-dot1xpmhistorydata.c
 * Per-attribute dissection for the Dot1X Performance Monitoring History
 * Data Managed Entity (class 292).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so all attributes are plain counters, matching Go's generic
 * fallback.
 */

#include "omci-me.h"

void omci_me_dot1xpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_dot1xpmhistorydata_attributes(void);

static int hf_dot1xpmhistorydata_interval_end_time = -1;
static int hf_dot1xpmhistorydata_threshold_data_1_2_id = -1;
static int hf_dot1xpmhistorydata_eapol_frames_received = -1;
static int hf_dot1xpmhistorydata_eapol_frames_transmitted = -1;
static int hf_dot1xpmhistorydata_eapol_start_frames_received = -1;
static int hf_dot1xpmhistorydata_eapol_logoff_frames_received = -1;
static int hf_dot1xpmhistorydata_invalid_eapol_frames_received = -1;
static int hf_dot1xpmhistorydata_eap_resp_id_frames_received = -1;
static int hf_dot1xpmhistorydata_eap_response_frames_received = -1;
static int hf_dot1xpmhistorydata_eap_initial_request_frames_transmitted = -1;
static int hf_dot1xpmhistorydata_eap_request_frames_transmitted = -1;
static int hf_dot1xpmhistorydata_eap_length_error_frames_received = -1;
static int hf_dot1xpmhistorydata_eap_success_frames_generated_autonomously = -1;
static int hf_dot1xpmhistorydata_eap_failure_frames_generated_autonomously = -1;

static const omci_attribute_t dot1xpmhistorydata_attrs[16] = {
    { &hf_dot1xpmhistorydata_interval_end_time,                             1, NULL },
    { &hf_dot1xpmhistorydata_threshold_data_1_2_id,                         2, NULL, TRUE },
    { &hf_dot1xpmhistorydata_eapol_frames_received,                        4, NULL },
    { &hf_dot1xpmhistorydata_eapol_frames_transmitted,                     4, NULL },
    { &hf_dot1xpmhistorydata_eapol_start_frames_received,                  4, NULL },
    { &hf_dot1xpmhistorydata_eapol_logoff_frames_received,                 4, NULL },
    { &hf_dot1xpmhistorydata_invalid_eapol_frames_received,                4, NULL },
    { &hf_dot1xpmhistorydata_eap_resp_id_frames_received,                  4, NULL },
    { &hf_dot1xpmhistorydata_eap_response_frames_received,                 4, NULL },
    { &hf_dot1xpmhistorydata_eap_initial_request_frames_transmitted,       4, NULL },
    { &hf_dot1xpmhistorydata_eap_request_frames_transmitted,               4, NULL },
    { &hf_dot1xpmhistorydata_eap_length_error_frames_received,             4, NULL },
    { &hf_dot1xpmhistorydata_eap_success_frames_generated_autonomously,    4, NULL },
    { &hf_dot1xpmhistorydata_eap_failure_frames_generated_autonomously,    4, NULL },
};

const omci_attribute_t *
omci_me_dot1xpmhistorydata_attributes(void)
{
    return dot1xpmhistorydata_attrs;
}

void
omci_me_dot1xpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_dot1xpmhistorydata_interval_end_time,
          { "Interval End Time", "omci.dot1xpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_threshold_data_1_2_id,
          { "Threshold data 1/2 ID", "omci.dot1xpmhistorydata.threshold_data_1_2_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eapol_frames_received,
          { "EAPOL frames received", "omci.dot1xpmhistorydata.eapol_frames_received", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eapol_frames_transmitted,
          { "EAPOL frames transmitted", "omci.dot1xpmhistorydata.eapol_frames_transmitted", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eapol_start_frames_received,
          { "EAPOL start frames received", "omci.dot1xpmhistorydata.eapol_start_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eapol_logoff_frames_received,
          { "EAPOL logoff frames received", "omci.dot1xpmhistorydata.eapol_logoff_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_invalid_eapol_frames_received,
          { "Invalid EAPOL frames received", "omci.dot1xpmhistorydata.invalid_eapol_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_resp_id_frames_received,
          { "EAP resp/id frames received", "omci.dot1xpmhistorydata.eap_resp_id_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_response_frames_received,
          { "EAP response frames received", "omci.dot1xpmhistorydata.eap_response_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_initial_request_frames_transmitted,
          { "EAP initial request frames transmitted", "omci.dot1xpmhistorydata.eap_initial_request_frames_transmitted",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_request_frames_transmitted,
          { "EAP request frames transmitted", "omci.dot1xpmhistorydata.eap_request_frames_transmitted",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_length_error_frames_received,
          { "EAP length error frames received", "omci.dot1xpmhistorydata.eap_length_error_frames_received",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_success_frames_generated_autonomously,
          { "EAP success frames generated autonomously", "omci.dot1xpmhistorydata.eap_success_frames_generated_autonomously",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xpmhistorydata_eap_failure_frames_generated_autonomously,
          { "EAP failure frames generated autonomously", "omci.dot1xpmhistorydata.eap_failure_frames_generated_autonomously",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
