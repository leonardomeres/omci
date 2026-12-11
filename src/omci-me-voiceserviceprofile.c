/* omci-me-voiceserviceprofile.c
 * Per-attribute dissection for the Voice Service Profile
 * Managed Entity (class 58).
 */

#include "omci-me.h"

void omci_me_voiceserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_voiceserviceprofile_attributes(void);

static int hf_voiceserviceprofile_announcement_type = -1;
static int hf_voiceserviceprofile_jitter_target = -1;
static int hf_voiceserviceprofile_jitter_buffer_max = -1;
static int hf_voiceserviceprofile_echo_cancel_ind = -1;
static int hf_voiceserviceprofile_pstn_protocol_variant = -1;
static int hf_voiceserviceprofile_dtmf_digit_levels = -1;
static int hf_voiceserviceprofile_dtmf_digit_duration = -1;
static int hf_voiceserviceprofile_hook_flash_minimum_time = -1;
static int hf_voiceserviceprofile_hook_flash_maximum_time = -1;
static int hf_voiceserviceprofile_tone_pattern_table = -1;
static int hf_voiceserviceprofile_tone_event_table = -1;
static int hf_voiceserviceprofile_ringing_pattern_table = -1;
static int hf_voiceserviceprofile_ringing_event_table = -1;
static int hf_voiceserviceprofile_network_specific_extensions_pointer = -1;

static const value_string voiceserviceprofile_announcement_type[] = {
    { 0x01, "Silence" },
    { 0x02, "Reorder tone" },
    { 0x03, "Fast busy" },
    { 0x04, "Voice announcement" },
    { 0xFF, "Not specified; ONU is free to make its own choice" },
    { 0, NULL }
};

static const value_string voiceserviceprofile_onoff[] = {
    { 0, "Off" },
    { 1, "On" },
    { 0, NULL }
};

static const char *
voiceserviceprofile_tone_event_desc(guint8 event)
{
    switch (event) {
    case 0:  return "Not used (clear table under set operation)";
    case 1:  return "Busy";
    case 2:  return "Confirmation";
    case 3:  return "Dial";
    case 4:  return "Message waiting";
    case 5:  return "Off-hook warning";
    case 6:  return "Ringback";
    case 7:  return "Reorder";
    case 8:  return "Stutter dial";
    case 9:  return "Call waiting 1";
    case 10: return "Call waiting 2";
    case 11: return "Call waiting 3";
    case 12: return "Call waiting 4";
    case 13: return "Alerting signal";
    case 14: return "Special dial";
    case 15: return "Special info";
    case 16: return "Release";
    case 17: return "Congestion";
    case 18: return "User defined 1";
    case 19: return "User defined 2";
    case 20: return "User defined 3";
    case 21: return "User defined 4";
    case 33: return "Intrusion";
    case 34: return "Dead tone";
    default: return "Reserved or undefined event";
    }
}

static const char *
voiceserviceprofile_ringing_event_desc(guint8 event)
{
    switch (event) {
    case 0:   return "Not used for get operation; clears table under set operation";
    case 1:   return "Default";
    case 2:   return "Splash";
    case 224: return "Vendor-specific";
    default:
        if (event >= 3 && event <= 223)
            return "Reserved";
        if (event >= 224)
            return "Vendor-specific";
        return "Unknown";
    }
}

/* Attribute 2 (Jitter target) and 7 (DTMF digit duration): plain milliseconds. */
static proto_item *
fmt_voiceserviceprofile_milliseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u milliseconds", raw);
}

/* Attribute 3 (Jitter buffer max): 0 = ONU internal default. */
static proto_item *
fmt_voiceserviceprofile_jitter_buffer_max(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "ONU uses its internal default");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u milliseconds", raw);
}

/* Attribute 6 (DTMF digit levels): signed dBm0, 0x8000 = ONU internal policy. */
static proto_item *
fmt_voiceserviceprofile_dtmf_digit_levels(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    gint32 raw = (gint16)tvb_get_ntohs(tvb, offset);
    if (raw == (gint16)0x8000) {
        return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                "ONU's internal policy (0x8000)");
    }
    return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, raw,
                                            "%d dBm0", raw);
}

/* Attributes 8/9 (Hook flash min/max time): 0 = ONU internal policy. */
static proto_item *
fmt_voiceserviceprofile_hook_flash_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                         guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "ONU internal policy");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u", raw);
}

/* Attribute 10 (Tone pattern table): one fixed-format 20-byte entry. */
static proto_item *
fmt_voiceserviceprofile_tone_pattern_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                            guint32 offset, guint16 length, int hf_attr)
{
    guint8 index = tvb_get_guint8(tvb, offset);
    gboolean tone_on = tvb_get_guint8(tvb, offset + 1) != 0;
    guint16 freq1 = tvb_get_ntohs(tvb, offset + 2);
    gint8 power1 = (gint8)tvb_get_guint8(tvb, offset + 4);
    guint16 freq2 = tvb_get_ntohs(tvb, offset + 5);
    gint8 power2 = (gint8)tvb_get_guint8(tvb, offset + 7);
    guint16 freq3 = tvb_get_ntohs(tvb, offset + 8);
    gint8 power3 = (gint8)tvb_get_guint8(tvb, offset + 10);
    guint16 freq4 = tvb_get_ntohs(tvb, offset + 11);
    gint8 power4 = (gint8)tvb_get_guint8(tvb, offset + 13);
    guint16 mod_freq = tvb_get_ntohs(tvb, offset + 14);
    gint8 mod_power = (gint8)tvb_get_guint8(tvb, offset + 16);
    guint16 duration = tvb_get_ntohs(tvb, offset + 17);
    guint8 next_entry = tvb_get_guint8(tvb, offset + 19);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "Entry %u, Tone on: %s, Freq1: %u Hz (%.1f dBm0), Freq2: %u Hz (%.1f dBm0), "
        "Freq3: %u Hz (%.1f dBm0), Freq4: %u Hz (%.1f dBm0), Mod freq: %u Hz (%.1f dBm0), "
        "Duration: %u ms, Next entry: %u",
        index, tone_on ? "True" : "False",
        freq1, power1 * -0.1, freq2, power2 * -0.1, freq3, power3 * -0.1,
        freq4, power4 * -0.1, mod_freq, mod_power * -0.1, duration, next_entry);
}

/* Attribute 11 (Tone event table): one fixed-format 7-byte entry. */
static proto_item *
fmt_voiceserviceprofile_tone_event_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                          guint32 offset, guint16 length, int hf_attr)
{
    guint8 event = tvb_get_guint8(tvb, offset);
    guint8 tone_pattern = tvb_get_guint8(tvb, offset + 1);
    guint16 tone_file = tvb_get_ntohs(tvb, offset + 2);
    guint8 repetitions = tvb_get_guint8(tvb, offset + 4);
    guint16 reserved = tvb_get_ntohs(tvb, offset + 5);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "Event %u (%s), Tone pattern: %u, Tone file: 0x%X, Repetitions: %u, Reserved: 0x%X",
        event, voiceserviceprofile_tone_event_desc(event), tone_pattern, tone_file,
        repetitions, reserved);
}

/* Attribute 12 (Ringing pattern table): one fixed-format 5-byte entry. */
static proto_item *
fmt_voiceserviceprofile_ringing_pattern_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                               guint32 offset, guint16 length, int hf_attr)
{
    guint8 index = tvb_get_guint8(tvb, offset);
    gboolean ringing_on = tvb_get_guint8(tvb, offset + 1) != 0;
    guint16 duration = tvb_get_ntohs(tvb, offset + 2);
    guint8 next_entry = tvb_get_guint8(tvb, offset + 4);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "Index %u, Ringing on: %s, Duration: %u ms, Next entry: %u",
        index, ringing_on ? "True" : "False", duration, next_entry);
}

/* Attribute 13 (Ringing event table): one fixed-format 7-byte entry. */
static proto_item *
fmt_voiceserviceprofile_ringing_event_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                             guint32 offset, guint16 length, int hf_attr)
{
    guint8 event = tvb_get_guint8(tvb, offset);
    guint8 ringing_pattern = tvb_get_guint8(tvb, offset + 1);
    guint16 ringing_file = tvb_get_ntohs(tvb, offset + 2);
    guint8 repetitions = tvb_get_guint8(tvb, offset + 4);
    guint16 ringing_text = tvb_get_ntohs(tvb, offset + 5);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "Event %u (%s), Ringing pattern: %u, Ringing file: %u, Repetitions: %u, Ringing text: %u",
        event, voiceserviceprofile_ringing_event_desc(event), ringing_pattern, ringing_file,
        repetitions, ringing_text);
}

/* Attribute 14 (Network specific extensions pointer): null pointer sentinel. */
static proto_item *
fmt_voiceserviceprofile_network_specific_extensions_pointer(proto_tree *tree, tvbuff_t *tvb,
                                                              packet_info *pinfo _U_, guint32 offset,
                                                              guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF || raw == 0x0000) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "Null pointer: %u", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u", raw);
}

static const omci_attribute_t voiceserviceprofile_attrs[16] = {
    { &hf_voiceserviceprofile_announcement_type,                   1, NULL, TRUE },
    { &hf_voiceserviceprofile_jitter_target,                       2, fmt_voiceserviceprofile_milliseconds, TRUE },
    { &hf_voiceserviceprofile_jitter_buffer_max,                   2, fmt_voiceserviceprofile_jitter_buffer_max, TRUE },
    { &hf_voiceserviceprofile_echo_cancel_ind,                     1, NULL, TRUE },
    { &hf_voiceserviceprofile_pstn_protocol_variant,                2, NULL, TRUE },
    { &hf_voiceserviceprofile_dtmf_digit_levels,                   2, fmt_voiceserviceprofile_dtmf_digit_levels, TRUE },
    { &hf_voiceserviceprofile_dtmf_digit_duration,                  2, fmt_voiceserviceprofile_milliseconds, TRUE },
    { &hf_voiceserviceprofile_hook_flash_minimum_time,             2, fmt_voiceserviceprofile_hook_flash_time, TRUE },
    { &hf_voiceserviceprofile_hook_flash_maximum_time,             2, fmt_voiceserviceprofile_hook_flash_time, TRUE },
    { &hf_voiceserviceprofile_tone_pattern_table,                  20, fmt_voiceserviceprofile_tone_pattern_table },
    { &hf_voiceserviceprofile_tone_event_table,                     7, fmt_voiceserviceprofile_tone_event_table },
    { &hf_voiceserviceprofile_ringing_pattern_table,                5, fmt_voiceserviceprofile_ringing_pattern_table },
    { &hf_voiceserviceprofile_ringing_event_table,                  7, fmt_voiceserviceprofile_ringing_event_table },
    { &hf_voiceserviceprofile_network_specific_extensions_pointer,  2, fmt_voiceserviceprofile_network_specific_extensions_pointer, TRUE },
};

const omci_attribute_t *
omci_me_voiceserviceprofile_attributes(void)
{
    return voiceserviceprofile_attrs;
}

void
omci_me_voiceserviceprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voiceserviceprofile_announcement_type,
          { "Announcement type", "omci.voiceserviceprofile.announcement_type", FT_UINT8, BASE_HEX,
            VALS(voiceserviceprofile_announcement_type), 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_jitter_target,
          { "Jitter target", "omci.voiceserviceprofile.jitter_target", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_jitter_buffer_max,
          { "Jitter buffer max", "omci.voiceserviceprofile.jitter_buffer_max", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_echo_cancel_ind,
          { "Echo cancel ind", "omci.voiceserviceprofile.echo_cancel_ind", FT_UINT8, BASE_DEC,
            VALS(voiceserviceprofile_onoff), 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_pstn_protocol_variant,
          { "PSTN protocol variant", "omci.voiceserviceprofile.pstn_protocol_variant", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_dtmf_digit_levels,
          { "DTMF digit levels", "omci.voiceserviceprofile.dtmf_digit_levels", FT_INT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_dtmf_digit_duration,
          { "DTMF digit duration", "omci.voiceserviceprofile.dtmf_digit_duration", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_hook_flash_minimum_time,
          { "Hook flash minimum time", "omci.voiceserviceprofile.hook_flash_minimum_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_hook_flash_maximum_time,
          { "Hook flash maximum time", "omci.voiceserviceprofile.hook_flash_maximum_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_tone_pattern_table,
          { "Tone pattern table", "omci.voiceserviceprofile.tone_pattern_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_tone_event_table,
          { "Tone event table", "omci.voiceserviceprofile.tone_event_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_ringing_pattern_table,
          { "Ringing pattern table", "omci.voiceserviceprofile.ringing_pattern_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_ringing_event_table,
          { "Ringing event table", "omci.voiceserviceprofile.ringing_event_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voiceserviceprofile_network_specific_extensions_pointer,
          { "Network specific extensions pointer", "omci.voiceserviceprofile.network_specific_extensions_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
