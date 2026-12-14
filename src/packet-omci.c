/* packet-omci.c
 * Dissector for the ITU-T G.988 OMCI (ONT Management and Control Interface) PDU.
 *
 * This dissector handles the OMCI message itself: Transaction Correlation ID,
 * Message Type (with AR/AK flags), Device ID (baseline/extended message set),
 * Managed Entity Class + Instance, content and trailer. It is registered
 * directly on ethertype 0x88B5 (OMCI carried bare over Ethernet), and is also
 * called directly by the TiBIT and Broadcom-Aspen transport dissectors once
 * they have stripped their own encapsulation.
 */

#include <epan/packet.h>
#include <string.h>

#include "omci-me.h"
#include "omci-relationship.h"
#include "omci-sequence.h"
#include "omci-flowgraph.h"

void omci_menu_register(int proto_omci);

void proto_register_omci(void);
void proto_reg_handoff_omci(void);

void omci_me_anig_register(int proto_omci);
const omci_attribute_t *omci_me_anig_attributes(void);

void omci_me_cardholder_register(int proto_omci);
const omci_attribute_t *omci_me_cardholder_attributes(void);

void omci_me_ontdata_register(int proto_omci);
const omci_attribute_t *omci_me_ontdata_attributes(void);

void omci_me_circuitpack_register(int proto_omci);
const omci_attribute_t *omci_me_circuitpack_attributes(void);

void omci_me_softwareimage_register(int proto_omci);
const omci_attribute_t *omci_me_softwareimage_attributes(void);

void omci_me_oltg_register(int proto_omci);
const omci_attribute_t *omci_me_oltg_attributes(void);

void omci_me_macbridgeportdesignationdata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportdesignationdata_attributes(void);

void omci_me_macbridgeportfiltertabledata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportfiltertabledata_attributes(void);

void omci_me_macbridgeportfilterpreassigntable_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportfilterpreassigntable_attributes(void);

void omci_me_pptppotsuni_register(int proto_omci);
const omci_attribute_t *omci_me_pptppotsuni_attributes(void);

void omci_me_pptpvideouni_register(int proto_omci);
const omci_attribute_t *omci_me_pptpvideouni_attributes(void);

void omci_me_veip_register(int proto_omci);
const omci_attribute_t *omci_me_veip_attributes(void);

void omci_me_gemportpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_gemportpmhistorydata_attributes(void);

void omci_me_galtdmprofile_register(int proto_omci);
const omci_attribute_t *omci_me_galtdmprofile_attributes(void);

void omci_me_thresholddata1_register(int proto_omci);
const omci_attribute_t *omci_me_thresholddata1_attributes(void);

void omci_me_thresholddata2_register(int proto_omci);
const omci_attribute_t *omci_me_thresholddata2_attributes(void);

void omci_me_protectiondata_register(int proto_omci);
const omci_attribute_t *omci_me_protectiondata_attributes(void);

void omci_me_portmappingpackageg_register(int proto_omci);
const omci_attribute_t *omci_me_portmappingpackageg_attributes(void);

void omci_me_dot1ratelimiter_register(int proto_omci);
const omci_attribute_t *omci_me_dot1ratelimiter_attributes(void);

void omci_me_ethernetpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata_attributes(void);

void omci_me_macbridgepmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgepmhistorydata_attributes(void);

void omci_me_macbridgeportpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportpmhistorydata_attributes(void);

void omci_me_ethernetpmhistorydata2_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata2_attributes(void);

void omci_me_ethernetpmhistorydata3_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata3_attributes(void);

void omci_me_ethernetpmhistorydata4_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata4_attributes(void);

void omci_me_ethernetframepmhistorydatads_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframepmhistorydatads_attributes(void);

void omci_me_ethernetframepmhistorydataus_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframepmhistorydataus_attributes(void);

void omci_me_ethernetframeextendedpm64bit_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframeextendedpm64bit_attributes(void);

void omci_me_galtdmpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_galtdmpmhistorydata_attributes(void);

void omci_me_galethernetpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_galethernetpmhistorydata_attributes(void);

void omci_me_fecpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_fecpmhistorydata_attributes(void);

void omci_me_enhancedfecpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_enhancedfecpmhistorydata_attributes(void);

void omci_me_multicastsubscribermonitor_register(int proto_omci);
const omci_attribute_t *omci_me_multicastsubscribermonitor_attributes(void);

void omci_me_voiceserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_voiceserviceprofile_attributes(void);

void omci_me_iphostconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_iphostconfigdata_attributes(void);

void omci_me_iphostpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_iphostpmhistorydata_attributes(void);

void omci_me_tcpudpconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_tcpudpconfigdata_attributes(void);

void omci_me_networkaddress_register(int proto_omci);
const omci_attribute_t *omci_me_networkaddress_attributes(void);

void omci_me_voipconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_voipconfigdata_attributes(void);

void omci_me_voipvoicectp_register(int proto_omci);
const omci_attribute_t *omci_me_voipvoicectp_attributes(void);

void omci_me_callcontrolpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_callcontrolpmhistorydata_attributes(void);

void omci_me_voiplinestatus_register(int proto_omci);
const omci_attribute_t *omci_me_voiplinestatus_attributes(void);

void omci_me_voipmediaprofile_register(int proto_omci);
const omci_attribute_t *omci_me_voipmediaprofile_attributes(void);

void omci_me_rtpprofiledata_register(int proto_omci);
const omci_attribute_t *omci_me_rtpprofiledata_attributes(void);

void omci_me_rtppmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_rtppmhistorydata_attributes(void);

void omci_me_networkdialplantable_register(int proto_omci);
const omci_attribute_t *omci_me_networkdialplantable_attributes(void);

void omci_me_voipapplicationserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_voipapplicationserviceprofile_attributes(void);

void omci_me_authenticationsecuritymethod_register(int proto_omci);
const omci_attribute_t *omci_me_authenticationsecuritymethod_attributes(void);

void omci_me_sipagentconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_sipagentconfigdata_attributes(void);

void omci_me_sipuserdata_register(int proto_omci);
const omci_attribute_t *omci_me_sipuserdata_attributes(void);

void omci_me_ipv6hostconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_ipv6hostconfigdata_attributes(void);

void omci_me_largestring_register(int proto_omci);
const omci_attribute_t *omci_me_largestring_attributes(void);

void omci_me_ontremotedebug_register(int proto_omci);
const omci_attribute_t *omci_me_ontremotedebug_attributes(void);

void omci_me_equipmentprotectionprofile_register(int proto_omci);
const omci_attribute_t *omci_me_equipmentprotectionprofile_attributes(void);

void omci_me_equipmentextensionpackage_register(int proto_omci);
const omci_attribute_t *omci_me_equipmentextensionpackage_attributes(void);

void omci_me_omci_register(int proto_omci);
const omci_attribute_t *omci_me_omci_attributes(void);

void omci_me_dot1xportextensionpackage_register(int proto_omci);
const omci_attribute_t *omci_me_dot1xportextensionpackage_attributes(void);

void omci_me_dot1xconfigurationprofile_register(int proto_omci);
const omci_attribute_t *omci_me_dot1xconfigurationprofile_attributes(void);

void omci_me_dot1xpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_dot1xpmhistorydata_attributes(void);

void omci_me_dot1agmep_register(int proto_omci);
const omci_attribute_t *omci_me_dot1agmep_attributes(void);

void omci_me_filetransfercontroller_register(int proto_omci);
const omci_attribute_t *omci_me_filetransfercontroller_attributes(void);

void omci_me_pptpethernetuni_register(int proto_omci);
const omci_attribute_t *omci_me_pptpethernetuni_attributes(void);

void omci_me_macbridgeserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeserviceprofile_attributes(void);

void omci_me_macbridgeportconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportconfigdata_attributes(void);

void omci_me_vlantaggingfilterdata_register(int proto_omci);
const omci_attribute_t *omci_me_vlantaggingfilterdata_attributes(void);

void omci_me_8021pmapperserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_8021pmapperserviceprofile_attributes(void);

void omci_me_onupowershedding_register(int proto_omci);
const omci_attribute_t *omci_me_onupowershedding_attributes(void);

void omci_me_evtocd_register(int proto_omci);
const omci_attribute_t *omci_me_evtocd_attributes(void);

void omci_me_onug_register(int proto_omci);
const omci_attribute_t *omci_me_onug_attributes(void);

void omci_me_onu2g_register(int proto_omci);
const omci_attribute_t *omci_me_onu2g_attributes(void);

void omci_me_tcont_register(int proto_omci);
const omci_attribute_t *omci_me_tcont_attributes(void);

void omci_me_unig_register(int proto_omci);
const omci_attribute_t *omci_me_unig_attributes(void);

void omci_me_gemiwtp_register(int proto_omci);
const omci_attribute_t *omci_me_gemiwtp_attributes(void);

void omci_me_gemportnetworkctp_register(int proto_omci);
const omci_attribute_t *omci_me_gemportnetworkctp_attributes(void);

void omci_me_galethernetprofile_register(int proto_omci);
const omci_attribute_t *omci_me_galethernetprofile_attributes(void);

void omci_me_priorityqueueg_register(int proto_omci);
const omci_attribute_t *omci_me_priorityqueueg_attributes(void);

void omci_me_trafficschedulerg_register(int proto_omci);
const omci_attribute_t *omci_me_trafficschedulerg_attributes(void);

void omci_me_trafficdescriptor_register(int proto_omci);
const omci_attribute_t *omci_me_trafficdescriptor_attributes(void);

void omci_me_multicastgemiwtp_register(int proto_omci);
const omci_attribute_t *omci_me_multicastgemiwtp_attributes(void);

void omci_me_multicastoperprofile_register(int proto_omci);
const omci_attribute_t *omci_me_multicastoperprofile_attributes(void);

void omci_me_multicastsubscriberconfiginfo_register(int proto_omci);
const omci_attribute_t *omci_me_multicastsubscriberconfiginfo_attributes(void);

void omci_me_ethernetframeextendedpm_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframeextendedpm_attributes(void);

void omci_me_gemportnetworkctppmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_gemportnetworkctppmhistorydata_attributes(void);

/* Pointer resolvers for the relationship diagram feature (see
 * omci-relationship.h): one per ME class whose attributes can point at
 * another ME instance. Only a curated subset of classes has one so far
 * (matching omci_tools' "simplified" relationship diagram mode); the rest
 * return no pointers via find_me_pointer_resolver() until ported. */
guint omci_me_macbridgeportconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                       omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_8021pmapperserviceprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_iphostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_evtocd_resolve_pointer(const guint32 raw_attrs[16],
                                     omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_gemiwtp_resolve_pointer(const guint32 raw_attrs[16],
                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_gemportnetworkctp_resolve_pointer(const guint32 raw_attrs[16],
                                                 omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_priorityqueueg_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_multicastgemiwtp_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_veip_resolve_pointer(const guint32 raw_attrs[16],
                                   omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_ipv6hostconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                  omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_trafficschedulerg_resolve_pointer(const guint32 raw_attrs[16],
                                                 omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_ethernetpmhistorydata_resolve_pointer(const guint32 raw_attrs[16],
                                                     omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_macbridgepmhistorydata_resolve_pointer(const guint32 raw_attrs[16],
                                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_macbridgeportpmhistorydata_resolve_pointer(const guint32 raw_attrs[16],
                                                          omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_ethernetpmhistorydata2_resolve_pointer(const guint32 raw_attrs[16],
                                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_callcontrolpmhistorydata_resolve_pointer(const guint32 raw_attrs[16],
                                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_ethernetpmhistorydata3_resolve_pointer(const guint32 raw_attrs[16],
                                                      omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_tcpudpconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_networkaddress_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_voipconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_voipvoicectp_resolve_pointer(const guint32 raw_attrs[16],
                                           omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_voipmediaprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_rtpprofiledata_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_voipapplicationserviceprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_sipagentconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                  omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_sipuserdata_resolve_pointer(const guint32 raw_attrs[16],
                                           omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_unig_resolve_pointer(const guint32 raw_attrs[16],
                                    omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_dot1xconfigurationprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                          omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_dot1ratelimiter_resolve_pointer(const guint32 raw_attrs[16],
                                               omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_dot1agmep_resolve_pointer(const guint32 raw_attrs[16],
                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
guint omci_me_multicastsubscriberconfiginfo_resolve_pointer(const guint32 raw_attrs[16],
                                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int proto_omci = -1;

static int hf_omci_trans_corr = -1;
static int hf_omci_msg_type_byte = -1;
static int hf_omci_ar = -1;
static int hf_omci_ak = -1;
static int hf_omci_direction = -1;
static int hf_omci_message_type = -1;
static int hf_omci_device_id = -1;
static int hf_omci_me_id = -1;
static int hf_omci_me_class = -1;
static int hf_omci_me_instance = -1;
static int hf_omci_content_length = -1;
static int hf_omci_content = -1;
static int hf_omci_result = -1;
static int hf_omci_attr_mask = -1;
static int hf_omci_attr_requested = -1;
static int hf_omci_reported_me_id = -1;
static int hf_omci_reported_me_class = -1;
static int hf_omci_reported_me_instance = -1;
static int hf_omci_trailer = -1;

/* Software Image (ME class 7) download/activate/commit action messages
 * (G.988 Appendix A.2.23-A.3.32); see dissect_omci_software_download(). */
static int hf_omci_sw_window_size = -1;
static int hf_omci_sw_image_size = -1;
static int hf_omci_sw_circuit_pack_count = -1;
static int hf_omci_sw_image_instance = -1;
static int hf_omci_sw_instances_responding = -1;
static int hf_omci_sw_section_number = -1;
static int hf_omci_sw_section_data = -1;
static int hf_omci_sw_crc32 = -1;
static int hf_omci_sw_activate_action = -1;

static int ett_omci = -1;
static int ett_omci_msg_type = -1;
static int ett_omci_me_id = -1;
static int ett_omci_reported_me = -1;
static int ett_omci_attributes = -1;

/* BASE_CUSTOM formatter: render the 16-bit attribute mask as a grouped
 * binary string (e.g. "0000 0000 0100 1100") instead of plain hex, so it's
 * easy to see at a glance which attributes are set/requested. */
static void
attr_mask_format(gchar *buf, guint32 value)
{
    int pos = 0;

    for (int bit = 15; bit >= 0; bit--) {
        buf[pos++] = ((value >> bit) & 1) ? '1' : '0';
        if (bit % 4 == 0 && bit != 0)
            buf[pos++] = ' ';
    }
    buf[pos] = '\0';
}

#define OMCI_BASELINE_CONTENT_LEN 32
#define OMCI_TRAILER_LEN 4

/* OMCI message type codes, per ITU-T G.988 */
#define OMCI_MT_CREATE                      4
#define OMCI_MT_CREATE_COMPLETE_CONNECTION  5
#define OMCI_MT_DELETE                      6
#define OMCI_MT_DELETE_COMPLETE_CONNECTION  7
#define OMCI_MT_SET                         8
#define OMCI_MT_GET                         9
#define OMCI_MT_GET_COMPLETE_CONNECTION    10
#define OMCI_MT_GET_ALL_ALARMS             11
#define OMCI_MT_GET_ALL_ALARMS_NEXT        12
#define OMCI_MT_MIB_UPLOAD                 13
#define OMCI_MT_MIB_UPLOAD_NEXT            14
#define OMCI_MT_MIB_RESET                  15
#define OMCI_MT_ALARM                      16
#define OMCI_MT_ATTRIBUTE_VALUE_CHANGE     17
#define OMCI_MT_TEST                       18
#define OMCI_MT_START_SOFTWARE_DOWNLOAD    19
#define OMCI_MT_DOWNLOAD_SECTION           20
#define OMCI_MT_END_SOFTWARE_DOWNLOAD      21
#define OMCI_MT_ACTIVATE_SOFTWARE          22
#define OMCI_MT_COMMIT_SOFTWARE            23
#define OMCI_MT_SYNCHRONIZE_TIME           24
#define OMCI_MT_REBOOT                     25
#define OMCI_MT_GET_NEXT                   26
#define OMCI_MT_TEST_RESULT                27
#define OMCI_MT_GET_CURRENT_DATA           28
#define OMCI_MT_SET_TABLE                  29

static const value_string omci_message_types[] = {
    { OMCI_MT_CREATE,                     "Create" },
    { OMCI_MT_CREATE_COMPLETE_CONNECTION,  "Create Complete Connection" },
    { OMCI_MT_DELETE,                      "Delete" },
    { OMCI_MT_DELETE_COMPLETE_CONNECTION,  "Delete Complete Connection" },
    { OMCI_MT_SET,                         "Set" },
    { OMCI_MT_GET,                         "Get" },
    { OMCI_MT_GET_COMPLETE_CONNECTION,     "Get Complete Connection" },
    { OMCI_MT_GET_ALL_ALARMS,              "Get All Alarms" },
    { OMCI_MT_GET_ALL_ALARMS_NEXT,         "Get All Alarms Next" },
    { OMCI_MT_MIB_UPLOAD,                  "MIB Upload" },
    { OMCI_MT_MIB_UPLOAD_NEXT,             "MIB Upload Next" },
    { OMCI_MT_MIB_RESET,                   "MIB Reset" },
    { OMCI_MT_ALARM,                       "Alarm" },
    { OMCI_MT_ATTRIBUTE_VALUE_CHANGE,      "Attribute Value Change" },
    { OMCI_MT_TEST,                        "Test" },
    { OMCI_MT_START_SOFTWARE_DOWNLOAD,     "Start Software Download" },
    { OMCI_MT_DOWNLOAD_SECTION,            "Download Section" },
    { OMCI_MT_END_SOFTWARE_DOWNLOAD,       "End Software Download" },
    { OMCI_MT_ACTIVATE_SOFTWARE,           "Activate Software" },
    { OMCI_MT_COMMIT_SOFTWARE,             "Commit Software" },
    { OMCI_MT_SYNCHRONIZE_TIME,            "Synchronize Time" },
    { OMCI_MT_REBOOT,                      "Reboot" },
    { OMCI_MT_GET_NEXT,                    "Get Next" },
    { OMCI_MT_TEST_RESULT,                 "Test Result" },
    { OMCI_MT_GET_CURRENT_DATA,            "Get Current Data" },
    { OMCI_MT_SET_TABLE,                   "Set Table" },
    { 0, NULL }
};

static const value_string omci_device_ids[] = {
    { 0x0A, "Baseline Message Set" },
    { 0x0B, "Extended Message Set" },
    { 0, NULL }
};

/* Result/Reason codes, per ITU-T G.988 clause 11.2.2. This is the first
 * content byte of (almost) every response, telling whether the request
 * was processed successfully or why it was rejected. Codes 7 and 8 are
 * left out, matching real OLT/ONU captures; a code that isn't listed here
 * still shows up fine, as "Unknown". */
static const value_string omci_result_codes[] = {
    { 0, "Command processed successfully" },
    { 1, "Command processing error" },
    { 2, "Command not supported" },
    { 3, "Parameter error" },
    { 4, "Unknown managed entity" },
    { 5, "Unknown managed entity instance" },
    { 6, "Device busy" },
    { 9, "Attribute(s) failed or unknown" },
    { 0, NULL }
};

/* Exposes omci_result_codes to omci-svg.c's sequence diagram renderer
 * without making the table itself non-static - same declare-at-point-of-
 * use style as the per-ME *_str() accessors it calls alongside this one. */
const char *
omci_result_code_str(guint8 code)
{
    return val_to_str_const(code, omci_result_codes, "Unknown");
}

/* Activate Software request, byte 9 bits 1-2 (G.988 Appendix A.3.29). */
static const value_string omci_sw_activate_actions[] = {
    { 0, "Activate image unconditionally" },
    { 1, "Activate image only if no POTS/VoIP calls are in progress" },
    { 2, "Activate image only if no emergency call is in progress" },
    { 3, "Reserved" },
    { 0, NULL }
};

#include "omci-me-class-names.inc"

typedef const omci_attribute_t *(*omci_me_attrs_fn)(void);

typedef struct {
    guint16 me_class;
    omci_me_attrs_fn get_attrs;
} omci_me_entry_t;

/* One line per ME that has an attribute table. */
static const omci_me_entry_t omci_me_table[] = {
    { 2, omci_me_ontdata_attributes }, /* ONT Data */
    { 5, omci_me_cardholder_attributes }, /* Cardholder */
    { 6, omci_me_circuitpack_attributes }, /* Circuit Pack */
    { 7, omci_me_softwareimage_attributes }, /* Software Image */
    { 131, omci_me_oltg_attributes }, /* OLT-G */
    { 48, omci_me_macbridgeportdesignationdata_attributes }, /* MAC bridge port designation data */
    { 49, omci_me_macbridgeportfiltertabledata_attributes }, /* MAC bridge port filter table data */
    { 53, omci_me_pptppotsuni_attributes }, /* PPTP POTS UNI */
    { 79, omci_me_macbridgeportfilterpreassigntable_attributes }, /* MAC bridge port filter preassign table */
    { 82, omci_me_pptpvideouni_attributes }, /* PPTP Video UNI */
    { 329, omci_me_veip_attributes }, /* Virtual Ethernet Interface Point */
    { 267, omci_me_gemportpmhistorydata_attributes }, /* GEM Port PM History Data */
    { 271, omci_me_galtdmprofile_attributes }, /* GAL TDM profile */
    { 273, omci_me_thresholddata1_attributes }, /* Threshold Data 1 */
    { 274, omci_me_thresholddata2_attributes }, /* Threshold Data 2 */
    { 279, omci_me_protectiondata_attributes }, /* Protection data */
    { 297, omci_me_portmappingpackageg_attributes }, /* Port mapping package-G */
    { 298, omci_me_dot1ratelimiter_attributes }, /* Dot1 rate limiter */
    { 24, omci_me_ethernetpmhistorydata_attributes }, /* Ethernet PM History Data */
    { 51, omci_me_macbridgepmhistorydata_attributes }, /* MAC Bridge PM History Data */
    { 52, omci_me_macbridgeportpmhistorydata_attributes }, /* MAC Bridge Port PM History Data */
    { 89, omci_me_ethernetpmhistorydata2_attributes }, /* Ethernet PM History Data 2 */
    { 255, omci_me_ethernetpmhistorydata4_attributes }, /* Ethernet PM History Data 4 */
    { 275, omci_me_galtdmpmhistorydata_attributes }, /* GAL TDM PM History Data */
    { 276, omci_me_galethernetpmhistorydata_attributes }, /* GAL Ethernet PM History Data */
    { 296, omci_me_ethernetpmhistorydata3_attributes }, /* Ethernet PM History Data 3 */
    { 311, omci_me_multicastsubscribermonitor_attributes }, /* Multicast Subscriber Monitor */
    { 312, omci_me_fecpmhistorydata_attributes }, /* FEC PM History Data */
    { 321, omci_me_ethernetframepmhistorydatads_attributes }, /* Ethernet Frame PM History Data DS */
    { 322, omci_me_ethernetframepmhistorydataus_attributes }, /* Ethernet Frame PM History Data US */
    { 425, omci_me_ethernetframeextendedpm64bit_attributes }, /* Ethernet frame extended PM 64 bit */
    { 453, omci_me_enhancedfecpmhistorydata_attributes }, /* Enhanced FEC PM History Data */
    { 263, omci_me_anig_attributes }, /* ANI-G */
    { 58, omci_me_voiceserviceprofile_attributes }, /* Voice service profile */
    { 134, omci_me_iphostconfigdata_attributes }, /* IP host config data */
    { 135, omci_me_iphostpmhistorydata_attributes }, /* IP Host Performance Monitoring History Data */
    { 136, omci_me_tcpudpconfigdata_attributes }, /* TCP/UDP config data */
    { 137, omci_me_networkaddress_attributes }, /* Network address */
    { 138, omci_me_voipconfigdata_attributes }, /* VoIP config data */
    { 139, omci_me_voipvoicectp_attributes }, /* VoIP voice CTP */
    { 140, omci_me_callcontrolpmhistorydata_attributes }, /* Call control performance monitoring history data */
    { 141, omci_me_voiplinestatus_attributes }, /* VoIP line status */
    { 142, omci_me_voipmediaprofile_attributes }, /* VoIP media profile */
    { 143, omci_me_rtpprofiledata_attributes }, /* RTP profile data */
    { 144, omci_me_rtppmhistorydata_attributes }, /* RTP performance monitoring history data */
    { 145, omci_me_networkdialplantable_attributes }, /* Network dial plan table */
    { 146, omci_me_voipapplicationserviceprofile_attributes }, /* VoIP application service profile */
    { 148, omci_me_authenticationsecuritymethod_attributes }, /* Authentication security method */
    { 150, omci_me_sipagentconfigdata_attributes }, /* SIP agent config data */
    { 153, omci_me_sipuserdata_attributes }, /* SIP user data */
    { 347, omci_me_ipv6hostconfigdata_attributes }, /* IPv6 host config data */
    { 157, omci_me_largestring_attributes }, /* Large string */
    { 158, omci_me_ontremotedebug_attributes }, /* ONT remote debug */
    { 159, omci_me_equipmentprotectionprofile_attributes }, /* Equipment protection profile */
    { 160, omci_me_equipmentextensionpackage_attributes }, /* Equipment extension package */
    { 287, omci_me_omci_attributes }, /* OMCI */
    { 290, omci_me_dot1xportextensionpackage_attributes }, /* Dot1X Port Extension Package */
    { 291, omci_me_dot1xconfigurationprofile_attributes }, /* Dot1X configuration profile */
    { 292, omci_me_dot1xpmhistorydata_attributes }, /* Dot1X performance monitoring history data */
    { 302, omci_me_dot1agmep_attributes }, /* Dot1ag MEP */
    { 318, omci_me_filetransfercontroller_attributes }, /* File transfer controller */
    { 11, omci_me_pptpethernetuni_attributes }, /* PPTP Ethernet UNI */
    { 45, omci_me_macbridgeserviceprofile_attributes }, /* MAC Bridge Service Profile */
    { 47, omci_me_macbridgeportconfigdata_attributes }, /* MAC bridge port configuration data */
    { 84, omci_me_vlantaggingfilterdata_attributes }, /* VLAN tagging filter data */
    { 130, omci_me_8021pmapperserviceprofile_attributes }, /* 802.1P Mapper Service Profile */
    { 133, omci_me_onupowershedding_attributes }, /* ONU Power Shedding */
    { 171, omci_me_evtocd_attributes }, /* Extended VLAN tagging operation configuration data */
    { 256, omci_me_onug_attributes }, /* ONU-G */
    { 257, omci_me_onu2g_attributes }, /* ONU2-G */
    { 262, omci_me_tcont_attributes }, /* T-CONT */
    { 264, omci_me_unig_attributes }, /* UNI-G */
    { 266, omci_me_gemiwtp_attributes }, /* GEM interworking Termination Point */
    { 268, omci_me_gemportnetworkctp_attributes }, /* GEM Port Network CTP */
    { 272, omci_me_galethernetprofile_attributes }, /* GAL Ethernet profile */
    { 277, omci_me_priorityqueueg_attributes }, /* Priority queue-G */
    { 278, omci_me_trafficschedulerg_attributes }, /* Traffic Scheduler-G */
    { 280, omci_me_trafficdescriptor_attributes }, /* Traffic Descriptor */
    { 281, omci_me_multicastgemiwtp_attributes }, /* Multicast GEM interworking termination point */
    { 309, omci_me_multicastoperprofile_attributes }, /* Multicast operations profile */
    { 310, omci_me_multicastsubscriberconfiginfo_attributes }, /* Multicast subscriber config info */
    { 334, omci_me_ethernetframeextendedpm_attributes }, /* Ethernet frame extended PM */
    { 341, omci_me_gemportnetworkctppmhistorydata_attributes }, /* GEM port network CTP PM history data */
    { 0, NULL }
};

static const omci_attribute_t *
find_me_attributes(guint16 me_class)
{
    const omci_me_entry_t *entry;
    for (entry = omci_me_table; entry->get_attrs != NULL; entry++) {
        if (entry->me_class == me_class)
            return entry->get_attrs();
    }
    return NULL;
}

typedef struct {
    guint16 me_class;
    omci_pointer_resolver_t resolve;
} omci_me_pointer_entry_t;

/* Only MEs that actually carry a pointer attribute need a line here;
 * everything else simply has no entry, which find_me_pointer_resolver()
 * reports the same way an ME with zero outgoing pointers would. */
static const omci_me_pointer_entry_t omci_me_pointer_table[] = {
    { 47,  omci_me_macbridgeportconfigdata_resolve_pointer },
    { 130, omci_me_8021pmapperserviceprofile_resolve_pointer },
    { 134, omci_me_iphostconfigdata_resolve_pointer },
    { 171, omci_me_evtocd_resolve_pointer },
    { 266, omci_me_gemiwtp_resolve_pointer },
    { 268, omci_me_gemportnetworkctp_resolve_pointer },
    { 277, omci_me_priorityqueueg_resolve_pointer },
    { 281, omci_me_multicastgemiwtp_resolve_pointer },
    { 329, omci_me_veip_resolve_pointer },
    { 347, omci_me_ipv6hostconfigdata_resolve_pointer },
    { 278, omci_me_trafficschedulerg_resolve_pointer },
    { 24,  omci_me_ethernetpmhistorydata_resolve_pointer },
    { 51,  omci_me_macbridgepmhistorydata_resolve_pointer },
    { 52,  omci_me_macbridgeportpmhistorydata_resolve_pointer },
    { 89,  omci_me_ethernetpmhistorydata2_resolve_pointer },
    { 140, omci_me_callcontrolpmhistorydata_resolve_pointer },
    { 296, omci_me_ethernetpmhistorydata3_resolve_pointer },
    { 136, omci_me_tcpudpconfigdata_resolve_pointer },
    { 137, omci_me_networkaddress_resolve_pointer },
    { 138, omci_me_voipconfigdata_resolve_pointer },
    { 139, omci_me_voipvoicectp_resolve_pointer },
    { 142, omci_me_voipmediaprofile_resolve_pointer },
    { 143, omci_me_rtpprofiledata_resolve_pointer },
    { 146, omci_me_voipapplicationserviceprofile_resolve_pointer },
    { 150, omci_me_sipagentconfigdata_resolve_pointer },
    { 153, omci_me_sipuserdata_resolve_pointer },
    { 264, omci_me_unig_resolve_pointer },
    { 291, omci_me_dot1xconfigurationprofile_resolve_pointer },
    { 298, omci_me_dot1ratelimiter_resolve_pointer },
    { 302, omci_me_dot1agmep_resolve_pointer },
    { 310, omci_me_multicastsubscriberconfiginfo_resolve_pointer },
    { 0, NULL }
};

static omci_pointer_resolver_t
find_me_pointer_resolver(guint16 me_class)
{
    const omci_me_pointer_entry_t *entry;
    for (entry = omci_me_pointer_table; entry->resolve != NULL; entry++) {
        if (entry->me_class == me_class)
            return entry->resolve;
    }
    return NULL;
}

/* A pointer attribute is always a 2-byte ME instance number per G.988;
 * other lengths are read too (for completeness) but never resolved as
 * pointers. Anything wider is reported as OMCI_RAW_UNSET - no ME pointer
 * attribute is ever that wide, so nothing of interest is lost. */
static guint32
read_raw_attr_value(tvbuff_t *tvb, guint32 offset, guint16 length)
{
    switch (length) {
    case 1: return tvb_get_guint8(tvb, offset);
    case 2: return tvb_get_ntohs(tvb, offset);
    case 3: return tvb_get_ntoh24(tvb, offset);
    case 4: return tvb_get_ntohl(tvb, offset);
    default: return OMCI_RAW_UNSET;
    }
}

/* Walks a 16-bit G.988 attribute mask (bit 15 = attribute #1 ... bit 0 =
 * attribute #16), adding one tree item per set bit using the ME's attribute
 * table. When show_values is FALSE (a bare Get request), only the attribute
 * numbers referenced by the mask are shown, since no value bytes follow it. */
static void
dissect_omci_attribute_mask(tvbuff_t *tvb, packet_info *pinfo, proto_tree *tree,
                             guint32 offset, guint32 limit, guint16 mask,
                             const omci_attribute_t *attrs, gboolean show_values,
                             guint32 raw_out[16], gchar *raw_text_out[16])
{
    int i;

    for (i = 0; i < 16; i++) {
        guint16 length;
        proto_item *item;

        if ((mask & (1 << (15 - i))) == 0)
            continue;

        if (!show_values) {
            proto_tree_add_none_format(tree, hf_omci_attr_requested, tvb, offset, 0,
                                        "Attribute %d requested", i + 1);
            continue;
        }

        length = attrs[i].length;
        if (length == 0 || offset + length > limit)
            break; /* undescribed attribute slot, or not enough bytes left to continue safely */

        if (raw_out != NULL)
            raw_out[i] = read_raw_attr_value(tvb, offset, length);
        if (raw_text_out != NULL && attrs[i].raw_text_capture != NULL)
            raw_text_out[i] = attrs[i].raw_text_capture(tvb, pinfo, offset, length);

        if (attrs[i].formatter) {
            item = attrs[i].formatter(tree, tvb, pinfo, offset, length, *attrs[i].hf);
        } else if (attrs[i].hf != NULL && *attrs[i].hf != -1) {
            item = proto_tree_add_item(tree, *attrs[i].hf, tvb, offset, length, ENC_BIG_ENDIAN);
        } else {
            item = proto_tree_add_bytes_format(tree, hf_omci_content, tvb, offset, length,
                                                NULL, "%u bytes, undescribed", length);
        }
        proto_item_prepend_text(item, "(%d): ", i + 1);
        offset += length;
    }
}

/* Create requests carry no attribute mask: the content is simply the
 * set-by-create attributes' values, back to back, in attribute-number
 * order (the ME's instance, attribute #1's usual counterpart, is already
 * given by the outer header and is never repeated here). Which attributes
 * are set-by-create is ME-specific, so it comes from each table's
 * set_by_create flag rather than being inferred from a mask. */
static void
dissect_omci_attribute_create_list(tvbuff_t *tvb, packet_info *pinfo, proto_tree *tree,
                                    guint32 offset, guint32 limit, const omci_attribute_t *attrs,
                                    guint32 raw_out[16], gchar *raw_text_out[16])
{
    int i;

    for (i = 0; i < 16; i++) {
        guint16 length;
        proto_item *item;

        if (!attrs[i].set_by_create)
            continue;

        length = attrs[i].length;
        if (length == 0 || offset + length > limit)
            break;

        if (raw_out != NULL)
            raw_out[i] = read_raw_attr_value(tvb, offset, length);
        if (raw_text_out != NULL && attrs[i].raw_text_capture != NULL)
            raw_text_out[i] = attrs[i].raw_text_capture(tvb, pinfo, offset, length);

        if (attrs[i].formatter) {
            item = attrs[i].formatter(tree, tvb, pinfo, offset, length, *attrs[i].hf);
        } else if (attrs[i].hf != NULL && *attrs[i].hf != -1) {
            item = proto_tree_add_item(tree, *attrs[i].hf, tvb, offset, length, ENC_BIG_ENDIAN);
        } else {
            item = proto_tree_add_bytes_format(tree, hf_omci_content, tvb, offset, length,
                                                NULL, "%u bytes, undescribed", length);
        }
        proto_item_prepend_text(item, "(%d): ", i + 1);
        offset += length;
    }
}

/* Software Image (ME class 7) download/activate/commit action messages:
 * Start/End Software Download, Download Section, Activate Software and
 * Commit Software (G.988 Appendix A.2.23-A.2.28 extended, A.3.23-A.3.32
 * baseline). Their content is fixed, message-type-specific framing, not an
 * attribute mask or create list, so it is dissected here rather than
 * through the generic attribute walker. The relative content offsets are
 * identical between the baseline and extended message sets (the extended
 * set's 2-byte content-length field is already consumed by the caller
 * before `offset` is computed), so one code path covers both.
 *
 * `offset` already points past the leading Result/Reason byte that every
 * response in this range carries (shown generically by the caller via
 * hf_omci_result) - callers pass content_start for a request and
 * content_start + 1 for a response. */
static void
dissect_omci_software_download(tvbuff_t *tvb, proto_tree *tree,
                                guint32 offset, guint32 limit, guint8 msg_type, gboolean ak)
{
    switch (msg_type) {
    case OMCI_MT_START_SOFTWARE_DOWNLOAD:
        if (!ak) {
            /* Window size-1 (1), Image size (4), Number of circuit packs
             * to update in parallel (1, spec range 1..9), then one 2-byte
             * software image ME ID per circuit pack. Real OLTs (e.g.
             * Nokia) have been seen sending 0 here while still including
             * one ME ID entry, so a 0 count is treated as 1. */
            guint8 window_size_m1, pack_count;
            guint32 i, n;

            if (offset + 6 > limit)
                break;
            window_size_m1 = tvb_get_guint8(tvb, offset);
            proto_tree_add_uint(tree, hf_omci_sw_window_size, tvb, offset, 1, window_size_m1 + 1);
            offset += 1;

            proto_tree_add_item(tree, hf_omci_sw_image_size, tvb, offset, 4, ENC_BIG_ENDIAN);
            offset += 4;

            pack_count = tvb_get_guint8(tvb, offset);
            proto_tree_add_item(tree, hf_omci_sw_circuit_pack_count, tvb, offset, 1, ENC_BIG_ENDIAN);
            offset += 1;

            n = pack_count > 0 ? pack_count : 1;
            for (i = 0; i < n && offset + 2 <= limit; i++) {
                proto_item *item = proto_tree_add_item(tree, hf_omci_sw_image_instance, tvb, offset, 2, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u: ", i + 1);
                offset += 2;
            }
        } else {
            /* Window size-1 (1, a counter-proposal), Number of instances
             * responding (1, spec range 0..9 - 0 means the single-target
             * case with no array that follows), then (ME ID, Result) pairs. */
            guint8 window_size_m1, n_resp;
            guint32 i;

            if (offset + 2 > limit)
                break;
            window_size_m1 = tvb_get_guint8(tvb, offset);
            proto_tree_add_uint(tree, hf_omci_sw_window_size, tvb, offset, 1, window_size_m1 + 1);
            offset += 1;

            n_resp = tvb_get_guint8(tvb, offset);
            proto_tree_add_item(tree, hf_omci_sw_instances_responding, tvb, offset, 1, ENC_BIG_ENDIAN);
            offset += 1;

            for (i = 0; i < n_resp && offset + 3 <= limit; i++) {
                proto_item *item;

                item = proto_tree_add_item(tree, hf_omci_sw_image_instance, tvb, offset, 2, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u: ", i + 1);
                offset += 2;

                item = proto_tree_add_item(tree, hf_omci_result, tvb, offset, 1, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u ", i + 1);
                offset += 1;
            }
        }
        break;

    case OMCI_MT_DOWNLOAD_SECTION:
        if (!ak) {
            /* Download section number (1, 0-based on the wire), then the
             * section's image data (up to 31 bytes baseline, 0-padded on
             * the final, partial section). */
            if (offset + 1 > limit)
                break;
            proto_tree_add_item(tree, hf_omci_sw_section_number, tvb, offset, 1, ENC_BIG_ENDIAN);
            offset += 1;
            if (offset < limit)
                proto_tree_add_item(tree, hf_omci_sw_section_data, tvb, offset, limit - offset, ENC_NA);
        } else {
            /* Download section number (1) echoing the request. */
            if (offset + 1 > limit)
                break;
            proto_tree_add_item(tree, hf_omci_sw_section_number, tvb, offset, 1, ENC_BIG_ENDIAN);
        }
        break;

    case OMCI_MT_END_SOFTWARE_DOWNLOAD:
        if (!ak) {
            /* CRC-32 over the whole image (4), Image size (4), Number of
             * parallel download instances (1, spec range 1..9, same 0
             * quirk as Start Software Download), then one 2-byte software
             * image ME ID per instance. */
            guint8 n_inst;
            guint32 i, n;

            if (offset + 9 > limit)
                break;
            proto_tree_add_item(tree, hf_omci_sw_crc32, tvb, offset, 4, ENC_BIG_ENDIAN);
            offset += 4;

            proto_tree_add_item(tree, hf_omci_sw_image_size, tvb, offset, 4, ENC_BIG_ENDIAN);
            offset += 4;

            n_inst = tvb_get_guint8(tvb, offset);
            proto_tree_add_item(tree, hf_omci_sw_circuit_pack_count, tvb, offset, 1, ENC_BIG_ENDIAN);
            offset += 1;

            n = n_inst > 0 ? n_inst : 1;
            for (i = 0; i < n && offset + 2 <= limit; i++) {
                proto_item *item = proto_tree_add_item(tree, hf_omci_sw_image_instance, tvb, offset, 2, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u: ", i + 1);
                offset += 2;
            }
        } else {
            /* Number of instances responding (1, spec range 0..9 - 0 means
             * the single-target case with no array that follows), then
             * (ME ID, Result) pairs; byte 9's Result (already shown
             * generically) reports "device busy" as long as any instance
             * is still being written to non-volatile storage. */
            guint8 n_resp;
            guint32 i;

            if (offset + 1 > limit)
                break;
            n_resp = tvb_get_guint8(tvb, offset);
            proto_tree_add_item(tree, hf_omci_sw_instances_responding, tvb, offset, 1, ENC_BIG_ENDIAN);
            offset += 1;

            for (i = 0; i < n_resp && offset + 3 <= limit; i++) {
                proto_item *item;

                item = proto_tree_add_item(tree, hf_omci_sw_image_instance, tvb, offset, 2, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u: ", i + 1);
                offset += 2;

                item = proto_tree_add_item(tree, hf_omci_result, tvb, offset, 1, ENC_BIG_ENDIAN);
                proto_item_prepend_text(item, "Circuit pack #%u ", i + 1);
                offset += 1;
            }
        }
        break;

    case OMCI_MT_ACTIVATE_SOFTWARE:
        /* Request: which image instance to activate, and under what
         * condition (byte 9 bits 1-2). Response: only the generic Result
         * byte, nothing more. */
        if (!ak && offset + 1 <= limit)
            proto_tree_add_item(tree, hf_omci_sw_activate_action, tvb, offset, 1, ENC_BIG_ENDIAN);
        break;

    case OMCI_MT_COMMIT_SOFTWARE:
    default:
        /* Commit Software's request has no content at all, and its
         * response carries only the generic Result byte. */
        break;
    }
}

static int
dissect_omci(tvbuff_t *tvb, packet_info *pinfo, proto_tree *tree, void *data _U_)
{
    proto_item *ti, *mt_item, *id_item;
    proto_tree *omci_tree, *id_tree;
    guint32 offset = 0;
    guint32 avail;
    guint8 mt_byte, msg_type, ar, ak, dev_id;
    guint16 trans_corr, me_class, me_instance;
    guint32 content_len;
    gboolean extended;
    gboolean have_result = FALSE;
    guint8 result_code = 0;

    static int * const mt_fields[] = {
        &hf_omci_ar,
        &hf_omci_ak,
        &hf_omci_message_type,
        NULL
    };

    if (tvb_reported_length(tvb) < 8)
        return 0;

    col_set_str(pinfo->cinfo, COL_PROTOCOL, "OMCI");
    col_clear(pinfo->cinfo, COL_INFO);

    ti = proto_tree_add_item(tree, proto_omci, tvb, 0, -1, ENC_NA);
    omci_tree = proto_item_add_subtree(ti, ett_omci);

    trans_corr = tvb_get_ntohs(tvb, offset);
    proto_tree_add_uint(omci_tree, hf_omci_trans_corr, tvb, offset, 2, trans_corr);
    offset += 2;

    /* Message type byte: bit 6 = AR (Acknowledge Request, set on requests),
     * bit 5 = AK (Acknowledgement, set on responses), bits 0-4 = message type. */
    mt_byte = tvb_get_guint8(tvb, offset);
    msg_type = mt_byte & 0x1F;
    ak = (mt_byte & 0x20) >> 5;
    ar = (mt_byte & 0x40) >> 6;
    mt_item = proto_tree_add_bitmask(omci_tree, tvb, offset, hf_omci_msg_type_byte,
                                      ett_omci_msg_type, mt_fields, ENC_BIG_ENDIAN);
    (void) mt_item;
    offset += 1;

    /* OMCI requests always originate at the OLT and responses always
     * originate at the ONU, regardless of which side actually captured or
     * forwarded the frame - so direction is derived from AK, not from
     * Ethernet/IP addresses. Exposed as its own field so it can be added
     * as a Wireshark column, not just read from the Info column text. */
    {
        proto_item *dir_item;

        dir_item = proto_tree_add_string(omci_tree, hf_omci_direction, tvb, 0, 0,
                                          ak ? "OLT <-- ONU" : "OLT --> ONU");
        proto_item_set_generated(dir_item);
    }

    dev_id = tvb_get_guint8(tvb, offset);
    extended = (dev_id == 0x0B);
    proto_tree_add_item(omci_tree, hf_omci_device_id, tvb, offset, 1, ENC_BIG_ENDIAN);
    offset += 1;

    me_class = tvb_get_ntohs(tvb, offset);
    me_instance = tvb_get_ntohs(tvb, offset + 2);
    id_item = proto_tree_add_none_format(omci_tree, hf_omci_me_id, tvb, offset, 4,
                                          "Managed Entity: %s (%u), Instance %u",
                                          val_to_str_const(me_class, omci_me_class_names, "Unknown"),
                                          me_class, me_instance);
    id_tree = proto_item_add_subtree(id_item, ett_omci_me_id);
    proto_tree_add_item(id_tree, hf_omci_me_class, tvb, offset, 2, ENC_BIG_ENDIAN);
    proto_tree_add_uint(id_tree, hf_omci_me_instance, tvb, offset + 2, 2, me_instance);
    offset += 4;

    if (extended) {
        if (tvb_reported_length_remaining(tvb, offset) >= 2) {
            content_len = tvb_get_ntohs(tvb, offset);
            proto_tree_add_uint(omci_tree, hf_omci_content_length, tvb, offset, 2, content_len);
            offset += 2;
        } else {
            content_len = 0;
        }
    } else {
        content_len = OMCI_BASELINE_CONTENT_LEN;
    }

    avail = tvb_reported_length_remaining(tvb, offset);
    if (content_len > avail)
        content_len = avail;

    /* MIB Upload Next responses carry the *reported* ME class/instance as the
     * first 4 bytes of their content; that is far more useful to show than the
     * outer header's fixed ME class (ONT Data, instance 0) used for this
     * message type, and it is also the ME class whose attribute table
     * applies to the rest of the content. */
    guint16 effective_me_class = me_class;
    guint16 effective_me_instance = me_instance;

    if (msg_type == OMCI_MT_MIB_UPLOAD_NEXT && ak == 1 && content_len >= 4) {
        proto_item *rep_item;
        proto_tree *rep_tree;
        guint16 rep_class = tvb_get_ntohs(tvb, offset);
        guint16 rep_instance = tvb_get_ntohs(tvb, offset + 2);

        effective_me_class = rep_class;
        effective_me_instance = rep_instance;

        rep_item = proto_tree_add_none_format(omci_tree, hf_omci_reported_me_id, tvb,
                                               offset, 4,
                                               "Reported Managed Entity: %s (%u), Instance %u",
                                               val_to_str_const(rep_class, omci_me_class_names, "Unknown"),
                                               rep_class, rep_instance);
        rep_tree = proto_item_add_subtree(rep_item, ett_omci_reported_me);
        proto_tree_add_item(rep_tree, hf_omci_reported_me_class, tvb, offset, 2, ENC_BIG_ENDIAN);
        proto_tree_add_uint(rep_tree, hf_omci_reported_me_instance, tvb, offset + 2, 2, rep_instance);
    }

    if (content_len > 0) {
        proto_item *content_item = proto_tree_add_item(omci_tree, hf_omci_content, tvb,
                                                         offset, content_len, ENC_NA);
        proto_tree *content_tree = proto_item_add_subtree(content_item, ett_omci_attributes);
        const omci_attribute_t *attrs = find_me_attributes(effective_me_class);
        guint32 content_start = offset;
        guint32 content_end = offset + content_len;

        /* Every response in the baseline message set starts its content with
         * a 1-byte Result/Reason code (G.988 clause 11.2.2), saying whether
         * the request - Create, Set, Delete, Get, Reboot, and so on - was
         * processed successfully or why it was rejected. MIB Upload, MIB
         * Upload Next, Get All Alarms and Get All Alarms Next are the
         * baseline exceptions: their responses carry only data, never a
         * result code. */
        if (ak == 1 && msg_type != OMCI_MT_MIB_UPLOAD &&
            msg_type != OMCI_MT_MIB_UPLOAD_NEXT &&
            msg_type != OMCI_MT_GET_ALL_ALARMS &&
            msg_type != OMCI_MT_GET_ALL_ALARMS_NEXT) {
            proto_tree_add_item(content_tree, hf_omci_result, tvb, content_start, 1, ENC_BIG_ENDIAN);
            have_result = TRUE;
            result_code = tvb_get_guint8(tvb, content_start);
        }

        if (attrs != NULL) {
            guint32 mask_offset = 0;    /* relative to content_start */
            gboolean have_mask = FALSE;
            gboolean show_values = TRUE;
            guint32 raw_attrs[16];
            gchar  *raw_text[16];
            int ri;
            omci_pointer_resolver_t resolver;
            omci_relationship_tap_data_t tap_data;

            for (ri = 0; ri < 16; ri++) {
                raw_attrs[ri] = OMCI_RAW_UNSET;
                raw_text[ri] = NULL;
            }

            if (msg_type == OMCI_MT_SET && ak == 0) {
                mask_offset = 0; have_mask = TRUE; show_values = TRUE;
            } else if (msg_type == OMCI_MT_GET && ak == 0) {
                mask_offset = 0; have_mask = TRUE; show_values = FALSE;
            } else if (msg_type == OMCI_MT_GET && ak == 1) {
                mask_offset = 1; have_mask = TRUE; show_values = TRUE;
            } else if (msg_type == OMCI_MT_MIB_UPLOAD_NEXT && ak == 1) {
                mask_offset = 4; have_mask = TRUE; show_values = TRUE;
            }

            if (have_mask && mask_offset + 2 <= content_len) {
                guint32 mask_abs_offset = content_start + mask_offset;
                guint16 mask = tvb_get_ntohs(tvb, mask_abs_offset);

                proto_tree_add_item(content_tree, hf_omci_attr_mask, tvb, mask_abs_offset, 2, ENC_BIG_ENDIAN);
                dissect_omci_attribute_mask(tvb, pinfo, content_tree, mask_abs_offset + 2, content_end,
                                             mask, attrs, show_values,
                                             show_values ? raw_attrs : NULL,
                                             show_values ? raw_text : NULL);
            } else if (msg_type == OMCI_MT_CREATE && ak == 0) {
                dissect_omci_attribute_create_list(tvb, pinfo, content_tree, content_start, content_end,
                                                    attrs, raw_attrs, raw_text);
            }

            /* Feed the relationship diagram's data layer (omci-relationship.c):
             * resolve any pointers this message's attribute values carry, and
             * let it track who created/touched this ME instance. A no-op,
             * cheap check when nothing is listening (see
             * omci_relationship_queue()). */
            tap_data.me_class = effective_me_class;
            tap_data.me_instance = effective_me_instance;
            tap_data.msg_type = msg_type;
            tap_data.ar = ar;
            tap_data.ak = ak;
            resolver = find_me_pointer_resolver(effective_me_class);
            tap_data.pointer_count = resolver ? resolver(raw_attrs, tap_data.pointers) : 0;
            memcpy(tap_data.raw_attrs, raw_attrs, sizeof(raw_attrs));
            memcpy(tap_data.raw_text, raw_text, sizeof(raw_text));
            omci_relationship_queue(pinfo, &tap_data);
        }

        if (msg_type >= OMCI_MT_START_SOFTWARE_DOWNLOAD && msg_type <= OMCI_MT_COMMIT_SOFTWARE) {
            guint32 sw_offset = content_start + (have_result ? 1 : 0);
            dissect_omci_software_download(tvb, content_tree, sw_offset, content_end, msg_type, ak);
        }

        offset += content_len;
    }

    /* Feed the sequence diagram's data layer (omci-sequence.c), for every
     * message regardless of ME class or content length (a Delete request
     * in particular carries no content at all) - unlike
     * omci_relationship_queue() above, which only fires for MEs with a
     * known attribute table. */
    {
        omci_sequence_tap_data_t seq_data;

        seq_data.frame_num   = pinfo->num;
        seq_data.me_class    = effective_me_class;
        seq_data.me_instance = effective_me_instance;
        seq_data.msg_type    = msg_type;
        seq_data.ar          = ar;
        seq_data.ak          = ak;
        seq_data.have_result = have_result;
        seq_data.result_code = result_code;
        omci_sequence_queue(pinfo, &seq_data);
    }

    avail = tvb_reported_length_remaining(tvb, offset);
    if (avail > 0) {
        guint32 trailer_len = (avail < OMCI_TRAILER_LEN) ? avail : OMCI_TRAILER_LEN;
        proto_tree_add_item(omci_tree, hf_omci_trailer, tvb, offset, trailer_len, ENC_NA);
    }

    /* Field widths are set to the longest possible value in each column
     * (longest message type + "Response", longest ME name + widest class
     * id), so the "|" separators line up across every row in the Info
     * column, not just the common ones. */
    {
        gchar action_buf[40];
        gchar me_buf[48];

        g_snprintf(action_buf, sizeof(action_buf), "%s %s",
                   val_to_str_const(msg_type, omci_message_types, "Unknown"),
                   ak ? "Response" : "Request");
        g_snprintf(me_buf, sizeof(me_buf), "%s(%u)",
                   val_to_str_const(effective_me_class, omci_me_class_names, "Unknown"),
                   effective_me_class);

        col_add_fstr(pinfo->cinfo, COL_INFO, "%s | %-35s | %-43s | Inst=%-5u",
                     ak ? "OLT <-- ONU" : "OLT --> ONU",
                     action_buf, me_buf, effective_me_instance);
    }

    proto_item_append_text(ti, ", %s %s, ME: %s",
                            val_to_str_const(msg_type, omci_message_types, "Unknown"),
                            ak ? "Response" : "Request",
                            val_to_str_const(effective_me_class, omci_me_class_names, "Unknown"));

    /* Surface the Result/Reason code right away, in the Info column and in
     * the top-level summary line, so a failed Create/Set (or any other
     * rejected request) stands out without opening the content subtree. */
    if (have_result) {
        const gchar *result_str = val_to_str_const(result_code, omci_result_codes, "Unknown");

        col_append_fstr(pinfo->cinfo, COL_INFO, " | Result=%s", result_str);
        proto_item_append_text(ti, ", Result: %s", result_str);
    }

    return tvb_captured_length(tvb);
}

void
proto_register_omci(void)
{
    static hf_register_info hf[] = {
        { &hf_omci_trans_corr,
          { "Transaction Correlation ID", "omci.trans_corr", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_msg_type_byte,
          { "Message Type Byte", "omci.msg_type_byte", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_ar,
          { "AR (Acknowledge Request)", "omci.ar", FT_BOOLEAN, 8,
            NULL, 0x40, "Set by the originator to request an acknowledgement", HFILL } },
        { &hf_omci_ak,
          { "AK (Acknowledgement)", "omci.ak", FT_BOOLEAN, 8,
            NULL, 0x20, "Set when this message acknowledges a prior request", HFILL } },
        { &hf_omci_direction,
          { "Direction", "omci.direction", FT_STRING, BASE_NONE,
            NULL, 0x0, "OLT/ONU direction derived from AK, not from Ethernet/IP addresses", HFILL } },
        { &hf_omci_message_type,
          { "Message Type", "omci.message_type", FT_UINT8, BASE_DEC,
            VALS(omci_message_types), 0x1F, NULL, HFILL } },
        { &hf_omci_device_id,
          { "Device ID", "omci.device_id", FT_UINT8, BASE_HEX,
            VALS(omci_device_ids), 0x0, NULL, HFILL } },
        { &hf_omci_me_id,
          { "Managed Entity", "omci.me_id", FT_NONE, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_me_class,
          { "Managed Entity Class", "omci.me_class", FT_UINT16, BASE_DEC,
            VALS(omci_me_class_names), 0x0, NULL, HFILL } },
        { &hf_omci_me_instance,
          { "Managed Entity Instance", "omci.me_instance", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_content_length,
          { "Content Length", "omci.content_length", FT_UINT16, BASE_DEC,
            NULL, 0x0, "Extended message set content length", HFILL } },
        { &hf_omci_content,
          { "Content", "omci.content", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_result,
          { "Result", "omci.result", FT_UINT8, BASE_DEC,
            VALS(omci_result_codes), 0x0, "Result/Reason code of the request this message responds to", HFILL } },
        { &hf_omci_attr_mask,
          { "Attribute Mask", "omci.attr_mask", FT_UINT16, BASE_CUSTOM,
            CF_FUNC(attr_mask_format), 0x0, NULL, HFILL } },
        { &hf_omci_attr_requested,
          { "Attribute Requested", "omci.attr_requested", FT_NONE, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_reported_me_id,
          { "Reported Managed Entity", "omci.reported_me_id", FT_NONE, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_reported_me_class,
          { "Reported Managed Entity Class", "omci.reported_me_class", FT_UINT16, BASE_DEC,
            VALS(omci_me_class_names), 0x0, NULL, HFILL } },
        { &hf_omci_reported_me_instance,
          { "Reported Managed Entity Instance", "omci.reported_me_instance", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_trailer,
          { "Trailer", "omci.trailer", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_sw_window_size,
          { "Window Size", "omci.sw.window_size", FT_UINT8, BASE_DEC,
            NULL, 0x0, "Decoded value; sent on the wire as (window size - 1)", HFILL } },
        { &hf_omci_sw_image_size,
          { "Image Size", "omci.sw.image_size", FT_UINT32, BASE_DEC,
            NULL, 0x0, "Software image size, in bytes", HFILL } },
        { &hf_omci_sw_circuit_pack_count,
          { "Number of Circuit Packs", "omci.sw.circuit_pack_count", FT_UINT8, BASE_DEC,
            NULL, 0x0, "Number of circuit packs to be updated in parallel", HFILL } },
        { &hf_omci_sw_image_instance,
          { "Software Image ME ID", "omci.sw.image_instance", FT_UINT16, BASE_HEX,
            NULL, 0x0, "MS byte: slot number (0 = ONU-G); LS byte: instance 0/1, or vendor-specific", HFILL } },
        { &hf_omci_sw_instances_responding,
          { "Number of Instances Responding", "omci.sw.instances_responding", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_sw_section_number,
          { "Download Section Number", "omci.sw.section_number", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_sw_section_data,
          { "Image Data", "omci.sw.section_data", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_sw_crc32,
          { "CRC-32", "omci.sw.crc32", FT_UINT32, BASE_HEX,
            NULL, 0x0, "Computed over the whole software image, excluding padding (ITU-T I.363.5)", HFILL } },
        { &hf_omci_sw_activate_action,
          { "Activate Action", "omci.sw.activate_action", FT_UINT8, BASE_DEC,
            VALS(omci_sw_activate_actions), 0x0, NULL, HFILL } },
    };

    static int *ett[] = {
        &ett_omci,
        &ett_omci_msg_type,
        &ett_omci_me_id,
        &ett_omci_reported_me,
        &ett_omci_attributes,
    };

    proto_omci = proto_register_protocol("OMCI", "OMCI", "omci");
    proto_register_field_array(proto_omci, hf, array_length(hf));
    proto_register_subtree_array(ett, array_length(ett));
    omci_relationship_register_tap(proto_omci);
    omci_sequence_register_tap(proto_omci);
    omci_flowgraph_register(proto_omci);
    omci_menu_register(proto_omci);
    omci_me_anig_register(proto_omci);
    omci_me_cardholder_register(proto_omci);
    omci_me_ontdata_register(proto_omci);
    omci_me_circuitpack_register(proto_omci);
    omci_me_softwareimage_register(proto_omci);
    omci_me_oltg_register(proto_omci);
    omci_me_macbridgeportdesignationdata_register(proto_omci);
    omci_me_macbridgeportfiltertabledata_register(proto_omci);
    omci_me_macbridgeportfilterpreassigntable_register(proto_omci);
    omci_me_pptppotsuni_register(proto_omci);
    omci_me_pptpvideouni_register(proto_omci);
    omci_me_veip_register(proto_omci);
    omci_me_gemportpmhistorydata_register(proto_omci);
    omci_me_galtdmprofile_register(proto_omci);
    omci_me_thresholddata1_register(proto_omci);
    omci_me_thresholddata2_register(proto_omci);
    omci_me_protectiondata_register(proto_omci);
    omci_me_portmappingpackageg_register(proto_omci);
    omci_me_dot1ratelimiter_register(proto_omci);
    omci_me_ethernetpmhistorydata_register(proto_omci);
    omci_me_macbridgepmhistorydata_register(proto_omci);
    omci_me_macbridgeportpmhistorydata_register(proto_omci);
    omci_me_ethernetpmhistorydata2_register(proto_omci);
    omci_me_ethernetpmhistorydata3_register(proto_omci);
    omci_me_ethernetpmhistorydata4_register(proto_omci);
    omci_me_ethernetframepmhistorydatads_register(proto_omci);
    omci_me_ethernetframepmhistorydataus_register(proto_omci);
    omci_me_ethernetframeextendedpm64bit_register(proto_omci);
    omci_me_galtdmpmhistorydata_register(proto_omci);
    omci_me_galethernetpmhistorydata_register(proto_omci);
    omci_me_fecpmhistorydata_register(proto_omci);
    omci_me_enhancedfecpmhistorydata_register(proto_omci);
    omci_me_multicastsubscribermonitor_register(proto_omci);
    omci_me_voiceserviceprofile_register(proto_omci);
    omci_me_iphostconfigdata_register(proto_omci);
    omci_me_iphostpmhistorydata_register(proto_omci);
    omci_me_tcpudpconfigdata_register(proto_omci);
    omci_me_networkaddress_register(proto_omci);
    omci_me_voipconfigdata_register(proto_omci);
    omci_me_voipvoicectp_register(proto_omci);
    omci_me_callcontrolpmhistorydata_register(proto_omci);
    omci_me_voiplinestatus_register(proto_omci);
    omci_me_voipmediaprofile_register(proto_omci);
    omci_me_rtpprofiledata_register(proto_omci);
    omci_me_rtppmhistorydata_register(proto_omci);
    omci_me_networkdialplantable_register(proto_omci);
    omci_me_voipapplicationserviceprofile_register(proto_omci);
    omci_me_authenticationsecuritymethod_register(proto_omci);
    omci_me_sipagentconfigdata_register(proto_omci);
    omci_me_sipuserdata_register(proto_omci);
    omci_me_ipv6hostconfigdata_register(proto_omci);
    omci_me_largestring_register(proto_omci);
    omci_me_ontremotedebug_register(proto_omci);
    omci_me_equipmentprotectionprofile_register(proto_omci);
    omci_me_equipmentextensionpackage_register(proto_omci);
    omci_me_omci_register(proto_omci);
    omci_me_dot1xportextensionpackage_register(proto_omci);
    omci_me_dot1xconfigurationprofile_register(proto_omci);
    omci_me_dot1xpmhistorydata_register(proto_omci);
    omci_me_dot1agmep_register(proto_omci);
    omci_me_filetransfercontroller_register(proto_omci);
    omci_me_pptpethernetuni_register(proto_omci);
    omci_me_macbridgeserviceprofile_register(proto_omci);
    omci_me_macbridgeportconfigdata_register(proto_omci);
    omci_me_vlantaggingfilterdata_register(proto_omci);
    omci_me_8021pmapperserviceprofile_register(proto_omci);
    omci_me_onupowershedding_register(proto_omci);
    omci_me_evtocd_register(proto_omci);
    omci_me_onug_register(proto_omci);
    omci_me_onu2g_register(proto_omci);
    omci_me_tcont_register(proto_omci);
    omci_me_unig_register(proto_omci);
    omci_me_gemiwtp_register(proto_omci);
    omci_me_gemportnetworkctp_register(proto_omci);
    omci_me_galethernetprofile_register(proto_omci);
    omci_me_priorityqueueg_register(proto_omci);
    omci_me_trafficschedulerg_register(proto_omci);
    omci_me_trafficdescriptor_register(proto_omci);
    omci_me_multicastgemiwtp_register(proto_omci);
    omci_me_multicastoperprofile_register(proto_omci);
    omci_me_multicastsubscriberconfiginfo_register(proto_omci);
    omci_me_ethernetframeextendedpm_register(proto_omci);
    omci_me_gemportnetworkctppmhistorydata_register(proto_omci);
    register_dissector("omci", dissect_omci, proto_omci);
}

void
proto_reg_handoff_omci(void)
{
    dissector_handle_t omci_handle = find_dissector("omci");
    dissector_add_uint("ethertype", 0x88B5, omci_handle);
}
