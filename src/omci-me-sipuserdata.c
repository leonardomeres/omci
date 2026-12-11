/* omci-me-sipuserdata.c
 * Per-attribute dissection for the SIP User Data
 * Managed Entity (class 153).
 */

#include "omci-me.h"

void omci_me_sipuserdata_register(int proto_omci);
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
