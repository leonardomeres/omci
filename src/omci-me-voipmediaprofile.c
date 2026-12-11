/* omci-me-voipmediaprofile.c
 * Per-attribute dissection for the VoIP Media Profile
 * Managed Entity (class 142).
 */

#include "omci-me.h"

void omci_me_voipmediaprofile_register(int proto_omci);
guint omci_me_voipmediaprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_voipmediaprofile_attributes(void);

static int hf_voipmediaprofile_fax_mode = -1;
static int hf_voipmediaprofile_voice_service_profile_pointer = -1;
static int hf_voipmediaprofile_codec_selection_1 = -1;
static int hf_voipmediaprofile_packet_period_selection_1 = -1;
static int hf_voipmediaprofile_silence_suppression_1 = -1;
static int hf_voipmediaprofile_codec_selection_2 = -1;
static int hf_voipmediaprofile_packet_period_selection_2 = -1;
static int hf_voipmediaprofile_silence_suppression_2 = -1;
static int hf_voipmediaprofile_codec_selection_3 = -1;
static int hf_voipmediaprofile_packet_period_selection_3 = -1;
static int hf_voipmediaprofile_silence_suppression_3 = -1;
static int hf_voipmediaprofile_codec_selection_4 = -1;
static int hf_voipmediaprofile_packet_period_selection_4 = -1;
static int hf_voipmediaprofile_silence_suppression_4 = -1;
static int hf_voipmediaprofile_oob_dtmf = -1;
static int hf_voipmediaprofile_rtp_profile_pointer = -1;

static const value_string voipmediaprofile_fax_mode[] = {
    { 0, "Passthru" },
    { 1, "ITU-T T.38" },
    { 0, NULL }
};

static const value_string voipmediaprofile_codec_selection[] = {
    { 0,  "PCMU - 8000Hz" },
    { 1,  "Reserved" },
    { 2,  "Reserved" },
    { 3,  "GSM - 8000Hz" },
    { 4,  "ITU-T G.723 - 8000Hz" },
    { 5,  "DVI4 - 8000Hz" },
    { 6,  "DVI4 - 16000Hz" },
    { 7,  "LPC - 8000Hz" },
    { 8,  "PCMA - 8000Hz" },
    { 9,  "ITU-T G.722 - 8000Hz" },
    { 10, "L16, 2 channels - 44100Hz" },
    { 11, "L16, 1 channel - 44100Hz" },
    { 12, "QCELP - 8000Hz" },
    { 13, "CN - 8000Hz" },
    { 14, "MPA - 90000Hz" },
    { 15, "ITU-T G.728 - 8000Hz" },
    { 16, "DVI4 - 11025Hz" },
    { 17, "DVI4 - 22050Hz" },
    { 18, "ITU-T G.729 - 8000Hz" },
    { 0, NULL }
};

static const value_string voipmediaprofile_onoff[] = {
    { 0, "Off" },
    { 1, "On" },
    { 0, NULL }
};

static const value_string voipmediaprofile_oob_dtmf[] = {
    { 0, "DTMF tones are carried in the PCM stream" },
    { 1, "DTMF signals are carried out of band via RTP or the associated signalling protocol" },
    { 0, NULL }
};

/* Attributes 4/7/10/13 (Packet period selection, 1st-4th order): plain milliseconds. */
static proto_item *
fmt_voipmediaprofile_milliseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u milliseconds", raw);
}

static const omci_attribute_t voipmediaprofile_attrs[16] = {
    { &hf_voipmediaprofile_fax_mode,                       1, NULL, TRUE },
    { &hf_voipmediaprofile_voice_service_profile_pointer,  2, NULL, TRUE },
    { &hf_voipmediaprofile_codec_selection_1,              1, NULL, TRUE },
    { &hf_voipmediaprofile_packet_period_selection_1,      1, fmt_voipmediaprofile_milliseconds, TRUE },
    { &hf_voipmediaprofile_silence_suppression_1,          1, NULL, TRUE },
    { &hf_voipmediaprofile_codec_selection_2,              1, NULL, TRUE },
    { &hf_voipmediaprofile_packet_period_selection_2,      1, fmt_voipmediaprofile_milliseconds, TRUE },
    { &hf_voipmediaprofile_silence_suppression_2,          1, NULL, TRUE },
    { &hf_voipmediaprofile_codec_selection_3,              1, NULL, TRUE },
    { &hf_voipmediaprofile_packet_period_selection_3,      1, fmt_voipmediaprofile_milliseconds, TRUE },
    { &hf_voipmediaprofile_silence_suppression_3,          1, NULL, TRUE },
    { &hf_voipmediaprofile_codec_selection_4,              1, NULL, TRUE },
    { &hf_voipmediaprofile_packet_period_selection_4,      1, fmt_voipmediaprofile_milliseconds, TRUE },
    { &hf_voipmediaprofile_silence_suppression_4,          1, NULL, TRUE },
    { &hf_voipmediaprofile_oob_dtmf,                       1, NULL, TRUE },
    { &hf_voipmediaprofile_rtp_profile_pointer,            2, NULL, TRUE },
};

const omci_attribute_t *
omci_me_voipmediaprofile_attributes(void)
{
    return voipmediaprofile_attrs;
}

void
omci_me_voipmediaprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voipmediaprofile_fax_mode,
          { "Fax mode", "omci.voipmediaprofile.fax_mode", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_fax_mode), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_voice_service_profile_pointer,
          { "Voice service profile pointer", "omci.voipmediaprofile.voice_service_profile_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_codec_selection_1,
          { "Codec selection (1st order)", "omci.voipmediaprofile.codec_selection_1", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_codec_selection), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_packet_period_selection_1,
          { "Packet period selection (1st order)", "omci.voipmediaprofile.packet_period_selection_1",
            FT_UINT8, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_silence_suppression_1,
          { "Silence suppression (1st order)", "omci.voipmediaprofile.silence_suppression_1",
            FT_UINT8, BASE_DEC, VALS(voipmediaprofile_onoff), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_codec_selection_2,
          { "Codec selection (2nd order)", "omci.voipmediaprofile.codec_selection_2", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_codec_selection), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_packet_period_selection_2,
          { "Packet period selection (2nd order)", "omci.voipmediaprofile.packet_period_selection_2",
            FT_UINT8, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_silence_suppression_2,
          { "Silence suppression (2nd order)", "omci.voipmediaprofile.silence_suppression_2",
            FT_UINT8, BASE_DEC, VALS(voipmediaprofile_onoff), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_codec_selection_3,
          { "Codec selection (3rd order)", "omci.voipmediaprofile.codec_selection_3", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_codec_selection), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_packet_period_selection_3,
          { "Packet period selection (3rd order)", "omci.voipmediaprofile.packet_period_selection_3",
            FT_UINT8, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_silence_suppression_3,
          { "Silence suppression (3rd order)", "omci.voipmediaprofile.silence_suppression_3",
            FT_UINT8, BASE_DEC, VALS(voipmediaprofile_onoff), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_codec_selection_4,
          { "Codec selection (4th order)", "omci.voipmediaprofile.codec_selection_4", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_codec_selection), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_packet_period_selection_4,
          { "Packet period selection (4th order)", "omci.voipmediaprofile.packet_period_selection_4",
            FT_UINT8, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_silence_suppression_4,
          { "Silence suppression (4th order)", "omci.voipmediaprofile.silence_suppression_4",
            FT_UINT8, BASE_DEC, VALS(voipmediaprofile_onoff), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_oob_dtmf,
          { "OOB DTMF", "omci.voipmediaprofile.oob_dtmf", FT_UINT8, BASE_DEC,
            VALS(voipmediaprofile_oob_dtmf), 0x0, NULL, HFILL } },
        { &hf_voipmediaprofile_rtp_profile_pointer,
          { "RTP profile pointer", "omci.voipmediaprofile.rtp_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (Voice service profile pointer) -> Voice service profile
 * (58); attribute 16 (RTP profile pointer) -> RTP profile data (143).
 * Mirrors omci_tools' DissectVoipMediaProfile. */
guint
omci_me_voipmediaprofile_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[1])) {
        out[n].target_me_class = 58;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    if (raw_attrs[15] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[15])) {
        out[n].target_me_class = 143;
        out[n].target_instance = (guint16) raw_attrs[15];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 16;
        n++;
    }
    return n;
}
