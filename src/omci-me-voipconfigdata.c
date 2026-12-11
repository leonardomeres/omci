/* omci-me-voipconfigdata.c
 * Per-attribute dissection for the VoIP Config Data
 * Managed Entity (class 138).
 */

#include "omci-me.h"

void omci_me_voipconfigdata_register(int proto_omci);
guint omci_me_voipconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_voipconfigdata_attributes(void);

static int hf_voipconfigdata_available_signalling_protocols = -1;
static int hf_voipconfigdata_signalling_protocol_used = -1;
static int hf_voipconfigdata_available_voip_configuration_methods = -1;
static int hf_voipconfigdata_voip_configuration_method_used = -1;
static int hf_voipconfigdata_voip_configuration_address_pointer = -1;
static int hf_voipconfigdata_voip_configuration_state = -1;
static int hf_voipconfigdata_retrieve_profile = -1;
static int hf_voipconfigdata_profile_version = -1;

static const value_string voipconfigdata_signalling_protocol_used[] = {
    { 0,   "None" },
    { 1,   "SIP" },
    { 2,   "ITU-T H.248" },
    { 3,   "MGCP" },
    { 255, "Selected by non-OMCI management interface" },
    { 0, NULL }
};

static const value_string voipconfigdata_voip_configuration_state[] = {
    { 0, "Inactive: configuration retrieval has not been attempted" },
    { 1, "Active: configuration was retrieved" },
    { 2, "Initializing: configuration is now being retrieved" },
    { 3, "Fault: configuration retrieval process failed" },
    { 0, NULL }
};

/* Attribute 1 (Available signalling protocols): bitmask. */
static proto_item *
fmt_voipconfigdata_available_signalling_protocols(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                    guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[128];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sSIP", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sITU-T H.248", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sMGCP", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No supported protocols");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 3 (Available VoIP configuration methods): bitmask, 4 bytes. */
static proto_item *
fmt_voipconfigdata_available_voip_configuration_methods(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                          guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    char buf[256];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x01) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sOMCI configuration", len ? ", " : "");
    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sConfiguration file retrieval", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sTR-069 configuration", len ? ", " : "");
    if (raw & 0x08) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sIETF sipping config framework", len ? ", " : "");
    if (raw & 0x10) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sTR-369 configuration", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No supported VoIP configuration methods");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 4 (VoIP configuration method used): enum with reserved/proprietary ranges. */
static proto_item *
fmt_voipconfigdata_voip_configuration_method_used(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                    guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    const char *text;

    switch (raw) {
    case 0: text = "Do not configure - ONU default"; break;
    case 1: text = "OMCI"; break;
    case 2: text = "Configuration file retrieval"; break;
    case 3: text = "BBF TR-069"; break;
    case 4: text = "IETF sipping config framework"; break;
    case 5: text = "BBF TR-369"; break;
    default:
        if (raw >= 6 && raw <= 240) {
            text = "Reserved by ITU-T";
        } else {
            text = "Proprietary vendor configuration methods";
        }
        break;
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", text);
}

static const omci_attribute_t voipconfigdata_attrs[16] = {
    { &hf_voipconfigdata_available_signalling_protocols,     1, fmt_voipconfigdata_available_signalling_protocols },
    { &hf_voipconfigdata_signalling_protocol_used,           1, NULL },
    { &hf_voipconfigdata_available_voip_configuration_methods, 4, fmt_voipconfigdata_available_voip_configuration_methods },
    { &hf_voipconfigdata_voip_configuration_method_used,     1, fmt_voipconfigdata_voip_configuration_method_used },
    { &hf_voipconfigdata_voip_configuration_address_pointer, 2, NULL },
    { &hf_voipconfigdata_voip_configuration_state,           1, NULL },
    { &hf_voipconfigdata_retrieve_profile,                   1, NULL },
    { &hf_voipconfigdata_profile_version,                   25, NULL },
};

const omci_attribute_t *
omci_me_voipconfigdata_attributes(void)
{
    return voipconfigdata_attrs;
}

void
omci_me_voipconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voipconfigdata_available_signalling_protocols,
          { "Available signalling protocols", "omci.voipconfigdata.available_signalling_protocols",
            FT_UINT8, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_signalling_protocol_used,
          { "Signalling protocol used", "omci.voipconfigdata.signalling_protocol_used", FT_UINT8, BASE_DEC,
            VALS(voipconfigdata_signalling_protocol_used), 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_available_voip_configuration_methods,
          { "Available VoIP configuration methods", "omci.voipconfigdata.available_voip_configuration_methods",
            FT_UINT32, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_voip_configuration_method_used,
          { "VoIP configuration method used", "omci.voipconfigdata.voip_configuration_method_used",
            FT_UINT8, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_voip_configuration_address_pointer,
          { "VoIP configuration address pointer", "omci.voipconfigdata.voip_configuration_address_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_voip_configuration_state,
          { "VoIP configuration state", "omci.voipconfigdata.voip_configuration_state", FT_UINT8, BASE_DEC,
            VALS(voipconfigdata_voip_configuration_state), 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_retrieve_profile,
          { "Retrieve profile", "omci.voipconfigdata.retrieve_profile", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipconfigdata_profile_version,
          { "Profile version", "omci.voipconfigdata.profile_version", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 5 (Retrieve profile pointer) -> Network address (137). Mirrors
 * omci_tools' DissectVoipConfigData. */
guint
omci_me_voipconfigdata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[4] == OMCI_RAW_UNSET || omci_pointer_is_null(raw_attrs[4]))
        return 0;

    out[0].target_me_class = 137;
    out[0].target_instance = (guint16) raw_attrs[4];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 5;
    return 1;
}
