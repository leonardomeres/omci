/* omci-me-sipuserdata.c
 * Per-attribute dissection for the SIP User Data
 * Managed Entity (class 153).
 */

#include "omci-me.h"

void omci_me_sipuserdata_register(int proto_omci);
guint omci_me_sipuserdata_resolve_pointer(const guint32 raw_attrs[16],
                                           omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_sipuserdata_attributes(void);

static int hf_sipuserdata_sip_agent_pointer = -1;
static int hf_sipuserdata_user_part_aor = -1;
static int hf_sipuserdata_sip_display_name = -1;
static int hf_sipuserdata_username_and_password = -1;
static int hf_sipuserdata_voicemail_server_sip_uri = -1;
static int hf_sipuserdata_voicemail_subscription_expiration_time = -1;
static int hf_sipuserdata_network_dial_plan_pointer = -1;
static int hf_sipuserdata_application_services_profile_pointer = -1;
static int hf_sipuserdata_feature_code_pointer = -1;
static int hf_sipuserdata_pptp_pointer = -1;
static int hf_sipuserdata_release_timer = -1;
static int hf_sipuserdata_roh_timer = -1;

/* Attribute 2 (User part AOR): 0xFFFF = null pointer, no AOR. */
static proto_item *
fmt_sipuserdata_user_part_aor(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                               guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "%u. Null Pointer. No AOR", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 6 (Voicemail subscription expiration time): 0 = implementation-specific. */
static proto_item *
fmt_sipuserdata_voicemail_subscription_expiration_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                         guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(
            tree, hf_attr, tvb, offset, length, raw,
            "0. SIP agent uses an implementation-specific value");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 11 (Release timer): 0 = ONU uses internal default. */
static proto_item *
fmt_sipuserdata_release_timer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                               guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "0. ONU uses internal default");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 12 (ROH timer): 0 = disables ROH timing, 255 = ONU internal default. */
static proto_item *
fmt_sipuserdata_roh_timer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                           guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "0. Disables ROH timing");
    }
    if (raw == 255) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "255. ONU uses internal default");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t sipuserdata_attrs[16] = {
    { &hf_sipuserdata_sip_agent_pointer,                         2, NULL, TRUE },
    { &hf_sipuserdata_user_part_aor,                             2, fmt_sipuserdata_user_part_aor, TRUE },
    { &hf_sipuserdata_sip_display_name,                         25, NULL },
    { &hf_sipuserdata_username_and_password,                     2, NULL, TRUE },
    { &hf_sipuserdata_voicemail_server_sip_uri,                  2, NULL, TRUE },
    { &hf_sipuserdata_voicemail_subscription_expiration_time,    4, fmt_sipuserdata_voicemail_subscription_expiration_time, TRUE },
    { &hf_sipuserdata_network_dial_plan_pointer,                 2, NULL, TRUE },
    { &hf_sipuserdata_application_services_profile_pointer,      2, NULL, TRUE },
    { &hf_sipuserdata_feature_code_pointer,                      2, NULL, TRUE },
    { &hf_sipuserdata_pptp_pointer,                              2, NULL, TRUE },
    { &hf_sipuserdata_release_timer,                             1, fmt_sipuserdata_release_timer },
    { &hf_sipuserdata_roh_timer,                                 1, fmt_sipuserdata_roh_timer },
};

const omci_attribute_t *
omci_me_sipuserdata_attributes(void)
{
    return sipuserdata_attrs;
}

void
omci_me_sipuserdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_sipuserdata_sip_agent_pointer,
          { "SIP agent pointer", "omci.sipuserdata.sip_agent_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_user_part_aor,
          { "User part AOR", "omci.sipuserdata.user_part_aor", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_sip_display_name,
          { "SIP display name", "omci.sipuserdata.sip_display_name", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_username_and_password,
          { "Username and password", "omci.sipuserdata.username_and_password", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_voicemail_server_sip_uri,
          { "Voicemail server SIP URI", "omci.sipuserdata.voicemail_server_sip_uri", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_voicemail_subscription_expiration_time,
          { "Voicemail subscription expiration time", "omci.sipuserdata.voicemail_subscription_expiration_time",
            FT_UINT32, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_network_dial_plan_pointer,
          { "Network dial plan pointer", "omci.sipuserdata.network_dial_plan_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_application_services_profile_pointer,
          { "Application services profile pointer", "omci.sipuserdata.application_services_profile_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_feature_code_pointer,
          { "Feature code pointer", "omci.sipuserdata.feature_code_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_pptp_pointer,
          { "PPTP pointer", "omci.sipuserdata.pptp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_release_timer,
          { "Release timer", "omci.sipuserdata.release_timer", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_sipuserdata_roh_timer,
          { "ROH timer", "omci.sipuserdata.roh_timer", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (SIP agent pointer) -> SIP agent config data (150);
 * attribute 2 (AOR pointer) -> Large string (157); attribute 4 (User
 * authentication) -> Authentication security method (148); attribute 5
 * (Voicemail server pointer) -> Network address (137); attribute 7
 * (Network dial plan pointer) -> Network dial plan table (145); attribute
 * 8 (App service profile pointer) -> VoIP application service profile
 * (146); attribute 9 (Feature access codes pointer) -> VoIP feature
 * access codes (147, not independently dissected by this plugin - shows
 * as a phantom node in complete mode); attribute 10 (PPTP pointer) ->
 * PPTP POTS UNI (53). Mirrors omci_tools' DissectSipUserData. */
guint
omci_me_sipuserdata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[0])) {
        out[n].target_me_class = 150;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }
    if (raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[1])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    if (raw_attrs[3] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[3])) {
        out[n].target_me_class = 148;
        out[n].target_instance = (guint16) raw_attrs[3];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 4;
        n++;
    }
    if (raw_attrs[4] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[4])) {
        out[n].target_me_class = 137;
        out[n].target_instance = (guint16) raw_attrs[4];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 5;
        n++;
    }
    if (raw_attrs[6] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[6])) {
        out[n].target_me_class = 145;
        out[n].target_instance = (guint16) raw_attrs[6];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 7;
        n++;
    }
    if (raw_attrs[7] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[7])) {
        out[n].target_me_class = 146;
        out[n].target_instance = (guint16) raw_attrs[7];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 8;
        n++;
    }
    if (raw_attrs[8] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[8])) {
        out[n].target_me_class = 147;
        out[n].target_instance = (guint16) raw_attrs[8];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 9;
        n++;
    }
    if (raw_attrs[9] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[9])) {
        out[n].target_me_class = 53;
        out[n].target_instance = (guint16) raw_attrs[9];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 10;
        n++;
    }
    return n;
}
