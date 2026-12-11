/* omci-me-voipapplicationserviceprofile.c
 * Per-attribute dissection for the VoIP Application Service Profile
 * Managed Entity (class 146).
 */

#include "omci-me.h"

void omci_me_voipapplicationserviceprofile_register(int proto_omci);
guint omci_me_voipapplicationserviceprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                             omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_voipapplicationserviceprofile_attributes(void);

static int hf_voipapplicationserviceprofile_cid_features = -1;
static int hf_voipapplicationserviceprofile_call_waiting_features = -1;
static int hf_voipapplicationserviceprofile_call_progress_or_transfer_features = -1;
static int hf_voipapplicationserviceprofile_call_presentation_features = -1;
static int hf_voipapplicationserviceprofile_direct_connect_feature = -1;
static int hf_voipapplicationserviceprofile_direct_connect_uri_pointer = -1;
static int hf_voipapplicationserviceprofile_bridged_line_agent_uri_pointer = -1;
static int hf_voipapplicationserviceprofile_conference_factory_uri_pointer = -1;
static int hf_voipapplicationserviceprofile_dial_tone_feature_delay = -1;
static int hf_voipapplicationserviceprofile_ip_host_pointer = -1;

/* Attribute 1 (CID features): bitmask. */
static proto_item *
fmt_voipapplicationserviceprofile_cid_features(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[512];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCalling number", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCalling name", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCID blocking (both number and name)", len ? ", " : "");
    if (raw & 0x08) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCID number - Permanent presentation status for number", len ? ", " : "");
    if (raw & 0x10) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCID name - Permanent presentation status for name", len ? ", " : "");
    if (raw & 0x20) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sAnonymous CID blocking (ACR)", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No features enabled (Default: 0x00)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 2 (Call waiting features): bitmask. */
static proto_item *
fmt_voipapplicationserviceprofile_call_waiting_features(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                          guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[128];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall waiting", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCaller ID announcement", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No features enabled (Default: 0x00)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 3 (Call progress or transfer features): 2-byte bitmask. */
static proto_item *
fmt_voipapplicationserviceprofile_call_progress_or_transfer_features(proto_tree *tree, tvbuff_t *tvb,
                                                                       packet_info *pinfo _U_, guint32 offset,
                                                                       guint16 length, int hf_attr)
{
    guint16 raw = tvb_get_ntohs(tvb, offset);
    char buf[512];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x0001) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%s3way", len ? ", " : "");
    if (raw & 0x0002) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall transfer", len ? ", " : "");
    if (raw & 0x0004) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall hold (sendonly SDP)", len ? ", " : "");
    if (raw & 0x0008) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall park", len ? ", " : "");
    if (raw & 0x0010) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sDo not disturb", len ? ", " : "");
    if (raw & 0x0020) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sFlash on emergency service call", len ? ", " : "");
    if (raw & 0x0040) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEmergency service originating hold", len ? ", " : "");
    if (raw & 0x0080) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%s6way", len ? ", " : "");
    if (raw & 0x0100) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall hold (0.0.0.0 connection address)", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No features enabled");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 4 (Call presentation features): 2-byte bitmask. */
static proto_item *
fmt_voipapplicationserviceprofile_call_presentation_features(proto_tree *tree, tvbuff_t *tvb,
                                                               packet_info *pinfo _U_, guint32 offset,
                                                               guint16 length, int hf_attr)
{
    guint16 raw = tvb_get_ntohs(tvb, offset);
    char buf[512];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x0001) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sMWI splash ring", len ? ", " : "");
    if (raw & 0x0002) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sMWI special dial tone", len ? ", " : "");
    if (raw & 0x0004) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sMWI visual indication", len ? ", " : "");
    if (raw & 0x0008) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sCall forwarding indication", len ? ", " : "");
    if (raw & 0x0010) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sDC voltage based visual MWI", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No features enabled");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 5 (Direct connect feature): bitmask. */
static proto_item *
fmt_voipapplicationserviceprofile_direct_connect_feature(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                           guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[128];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sDirect connect feature enabled", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sDial tone feature delay option", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No features enabled");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attributes 6/7/8 (URI pointers): no URI defined sentinel. */
static proto_item *
fmt_voipapplicationserviceprofile_uri_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                               guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF || raw == 0x0000) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "%u. No URI is defined", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 9 (Dial tone feature delay/warmline timer): 0 = vendor-specific. */
static proto_item *
fmt_voipapplicationserviceprofile_dial_tone_feature_delay(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                            guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "0 (vendor-specific implementation)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u seconds", raw);
}

static const omci_attribute_t voipapplicationserviceprofile_attrs[16] = {
    { &hf_voipapplicationserviceprofile_cid_features,                       1, fmt_voipapplicationserviceprofile_cid_features, TRUE },
    { &hf_voipapplicationserviceprofile_call_waiting_features,              1, fmt_voipapplicationserviceprofile_call_waiting_features, TRUE },
    { &hf_voipapplicationserviceprofile_call_progress_or_transfer_features, 2, fmt_voipapplicationserviceprofile_call_progress_or_transfer_features, TRUE },
    { &hf_voipapplicationserviceprofile_call_presentation_features,        2, fmt_voipapplicationserviceprofile_call_presentation_features, TRUE },
    { &hf_voipapplicationserviceprofile_direct_connect_feature,            1, fmt_voipapplicationserviceprofile_direct_connect_feature, TRUE },
    { &hf_voipapplicationserviceprofile_direct_connect_uri_pointer,        2, fmt_voipapplicationserviceprofile_uri_pointer, TRUE },
    { &hf_voipapplicationserviceprofile_bridged_line_agent_uri_pointer,    2, fmt_voipapplicationserviceprofile_uri_pointer, TRUE },
    { &hf_voipapplicationserviceprofile_conference_factory_uri_pointer,    2, fmt_voipapplicationserviceprofile_uri_pointer, TRUE },
    { &hf_voipapplicationserviceprofile_dial_tone_feature_delay,           2, fmt_voipapplicationserviceprofile_dial_tone_feature_delay },
    { &hf_voipapplicationserviceprofile_ip_host_pointer,                   2, NULL },
};

const omci_attribute_t *
omci_me_voipapplicationserviceprofile_attributes(void)
{
    return voipapplicationserviceprofile_attrs;
}

void
omci_me_voipapplicationserviceprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voipapplicationserviceprofile_cid_features,
          { "CID features", "omci.voipapplicationserviceprofile.cid_features", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_call_waiting_features,
          { "Call waiting features", "omci.voipapplicationserviceprofile.call_waiting_features", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_call_progress_or_transfer_features,
          { "Call progress or transfer features", "omci.voipapplicationserviceprofile.call_progress_or_transfer_features",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_call_presentation_features,
          { "Call presentation features", "omci.voipapplicationserviceprofile.call_presentation_features",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_direct_connect_feature,
          { "Direct connect feature", "omci.voipapplicationserviceprofile.direct_connect_feature", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_direct_connect_uri_pointer,
          { "Direct connect URI pointer", "omci.voipapplicationserviceprofile.direct_connect_uri_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_bridged_line_agent_uri_pointer,
          { "Bridged line agent URI pointer", "omci.voipapplicationserviceprofile.bridged_line_agent_uri_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_conference_factory_uri_pointer,
          { "Conference factory URI pointer", "omci.voipapplicationserviceprofile.conference_factory_uri_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_dial_tone_feature_delay,
          { "Dial tone feature delay/warmline timer", "omci.voipapplicationserviceprofile.dial_tone_feature_delay",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipapplicationserviceprofile_ip_host_pointer,
          { "IP host pointer", "omci.voipapplicationserviceprofile.ip_host_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attributes 6, 7, 8 (URI pointers) -> Network address (137), each
 * independently; attribute 10 (IP host config pointer) -> IP host config
 * data (134). Mirrors omci_tools' DissectVoipAppServiceProfile. */
guint
omci_me_voipapplicationserviceprofile_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;
    static const guint uri_attrs[] = { 6, 7, 8 };
    guint i;

    for (i = 0; i < G_N_ELEMENTS(uri_attrs); i++) {
        guint idx = uri_attrs[i] - 1;
        if (raw_attrs[idx] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[idx])) {
            out[n].target_me_class = 137;
            out[n].target_instance = (guint16) raw_attrs[idx];
            out[n].explicit_pointer = TRUE;
            out[n].direction = OMCI_PTR_DIR_NONE;
            out[n].source_attr = (guint8) uri_attrs[i];
            n++;
        }
    }
    if (raw_attrs[9] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[9])) {
        out[n].target_me_class = 134;
        out[n].target_instance = (guint16) raw_attrs[9];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 10;
        n++;
    }
    return n;
}
