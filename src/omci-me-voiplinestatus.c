/* omci-me-voiplinestatus.c
 * Per-attribute dissection for the VoIP Line Status
 * Managed Entity (class 141).
 */

#include "omci-me.h"

void omci_me_voiplinestatus_register(int proto_omci);
const omci_attribute_t *omci_me_voiplinestatus_attributes(void);

static int hf_voiplinestatus_voip_codec_used = -1;
static int hf_voiplinestatus_voip_voice_server_status = -1;
static int hf_voiplinestatus_voip_port_session_type = -1;
static int hf_voiplinestatus_voip_call_1_packet_period = -1;
static int hf_voiplinestatus_voip_call_2_packet_period = -1;
static int hf_voiplinestatus_voip_call_1_dest_addr = -1;
static int hf_voiplinestatus_voip_call_2_dest_addr = -1;
static int hf_voiplinestatus_voip_line_state = -1;
static int hf_voiplinestatus_emergency_call_status = -1;

static const value_string voiplinestatus_voip_codec_used[] = {
    { 0,  "PCMU" },
    { 1,  "Reserved" },
    { 2,  "Reserved" },
    { 3,  "GSM" },
    { 4,  "ITU-T G.723" },
    { 5,  "DVI4, 8 kHz" },
    { 6,  "DVI4, 16 kHz" },
    { 7,  "LPC" },
    { 8,  "PCMA" },
    { 9,  "ITU-T G.722" },
    { 10, "L16, 2 channels" },
    { 11, "L16, 1 channel" },
    { 12, "QCELP" },
    { 13, "CN" },
    { 14, "MPA" },
    { 15, "ITU-T G.728" },
    { 16, "DVI4, 11.025 kHz" },
    { 17, "DVI4, 22.050 kHz" },
    { 18, "ITU-T G.729" },
    { 0, NULL }
};

static const value_string voiplinestatus_voip_voice_server_status[] = {
    { 0,  "None/initial" },
    { 1,  "Registered" },
    { 2,  "In session" },
    { 3,  "Failed registration - icmp error" },
    { 4,  "Failed registration - failed tcp" },
    { 5,  "Failed registration - failed authentication" },
    { 6,  "Failed registration - timeout" },
    { 7,  "Failed registration - server fail code" },
    { 8,  "Failed invite - icmp error" },
    { 9,  "Failed invite - failed tcp" },
    { 10, "Failed invite - failed authentication" },
    { 11, "Failed invite - timeout" },
    { 12, "Failed invite - server fail code" },
    { 13, "Port not configured" },
    { 14, "Config done" },
    { 15, "Disabled by switch" },
    { 0, NULL }
};

static const value_string voiplinestatus_voip_port_session_type[] = {
    { 0, "Idle/none" },
    { 1, "2way" },
    { 2, "3way" },
    { 3, "Fax/modem" },
    { 4, "Telemetry" },
    { 5, "Conference" },
    { 0, NULL }
};

static const value_string voiplinestatus_voip_line_state[] = {
    { 0,  "Idle, on-hook" },
    { 1,  "Off-hook dial tone" },
    { 2,  "Dialling" },
    { 3,  "Ringing or FSK alerting/data" },
    { 4,  "Audible ringback" },
    { 5,  "Connecting" },
    { 6,  "Connected" },
    { 7,  "Disconnecting, audible indication" },
    { 8,  "ROH, no tone" },
    { 9,  "ROH with tone" },
    { 10, "Unknown or undefined" },
    { 0, NULL }
};

static const value_string voiplinestatus_emergency_call_status[] = {
    { 0, "No emergency call in progress" },
    { 1, "Emergency call in progress" },
    { 0, NULL }
};

/* Attributes 4/5 (VoIP call 1/2 packet period): plain milliseconds. */
static proto_item *
fmt_voiplinestatus_milliseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u milliseconds", raw);
}

static const omci_attribute_t voiplinestatus_attrs[16] = {
    { &hf_voiplinestatus_voip_codec_used,           2, NULL },
    { &hf_voiplinestatus_voip_voice_server_status,  1, NULL },
    { &hf_voiplinestatus_voip_port_session_type,    1, NULL },
    { &hf_voiplinestatus_voip_call_1_packet_period, 2, fmt_voiplinestatus_milliseconds },
    { &hf_voiplinestatus_voip_call_2_packet_period, 2, fmt_voiplinestatus_milliseconds },
    { &hf_voiplinestatus_voip_call_1_dest_addr,    25, NULL },
    { &hf_voiplinestatus_voip_call_2_dest_addr,    25, NULL },
    { &hf_voiplinestatus_voip_line_state,           1, NULL },
    { &hf_voiplinestatus_emergency_call_status,     1, NULL },
};

const omci_attribute_t *
omci_me_voiplinestatus_attributes(void)
{
    return voiplinestatus_attrs;
}

void
omci_me_voiplinestatus_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voiplinestatus_voip_codec_used,
          { "VoIP codec used", "omci.voiplinestatus.voip_codec_used", FT_UINT16, BASE_DEC,
            VALS(voiplinestatus_voip_codec_used), 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_voice_server_status,
          { "VoIP voice server status", "omci.voiplinestatus.voip_voice_server_status", FT_UINT8, BASE_DEC,
            VALS(voiplinestatus_voip_voice_server_status), 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_port_session_type,
          { "VoIP port session type", "omci.voiplinestatus.voip_port_session_type", FT_UINT8, BASE_DEC,
            VALS(voiplinestatus_voip_port_session_type), 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_call_1_packet_period,
          { "VoIP call 1 packet period", "omci.voiplinestatus.voip_call_1_packet_period", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_call_2_packet_period,
          { "VoIP call 2 packet period", "omci.voiplinestatus.voip_call_2_packet_period", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_call_1_dest_addr,
          { "VoIP call 1 dest addr", "omci.voiplinestatus.voip_call_1_dest_addr", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_call_2_dest_addr,
          { "VoIP call 2 dest addr", "omci.voiplinestatus.voip_call_2_dest_addr", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_voip_line_state,
          { "VoIP line state", "omci.voiplinestatus.voip_line_state", FT_UINT8, BASE_DEC,
            VALS(voiplinestatus_voip_line_state), 0x0, NULL, HFILL } },
        { &hf_voiplinestatus_emergency_call_status,
          { "Emergency call status", "omci.voiplinestatus.emergency_call_status", FT_UINT8, BASE_DEC,
            VALS(voiplinestatus_emergency_call_status), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
