/* omci-me-onug.c
 * Per-attribute dissection for the ONU-G Managed Entity (class 256).
 */

#include "omci-me.h"

void omci_me_onug_register(int proto_omci);
const omci_attribute_t *omci_me_onug_attributes(void);

static int hf_onug_vendor_id = -1;
static int hf_onug_version = -1;
static int hf_onug_serial_number = -1;
static int hf_onug_traffic_management_option = -1;
static int hf_onug_deprecated = -1;
static int hf_onug_battery_backup = -1;
static int hf_onug_administrative_state = -1;
static int hf_onug_operational_state = -1;
static int hf_onug_onu_survival_time = -1;
static int hf_onug_logical_onu_id = -1;
static int hf_onug_logical_password = -1;
static int hf_onug_credentials_status = -1;
static int hf_onug_extended_tc_layer_options = -1;

static const value_string onug_traffic_mgmt_option[] = {
    { 0, "Priority controlled and flexibly scheduled upstream traffic (0)" },
    { 1, "Rate controlled upstream traffic (1)" },
    { 2, "Priority and rate controlled (2)" },
    { 0, NULL }
};

static const value_string onug_battery_backup[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string onug_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string onug_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string onug_credentials_status[] = {
    { 0, "Initial state, status indeterminate" },
    { 1, "Successful authentication" },
    { 2, "Logical ONU ID (LOID) error" },
    { 3, "Password error" },
    { 4, "Duplicate LOID" },
    { 0, NULL }
};

/* Attribute 3 (Serial number, 8 bytes): the first four bytes are an
 * ASCII-encoded vendor ID, the last four are a vendor-controlled binary
 * serial number, not ASCII - printing the whole field as a string garbles
 * the binary half. Render it the conventional way: the vendor ID as text
 * directly followed by the binary half as 8 hex digits. */
static proto_item *
fmt_onug_serial_number(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                        guint32 offset, guint16 length, int hf_attr)
{
    char vendor_id[5];
    guint32 serial = tvb_get_ntohl(tvb, offset + 4);

    vendor_id[0] = (char) tvb_get_guint8(tvb, offset);
    vendor_id[1] = (char) tvb_get_guint8(tvb, offset + 1);
    vendor_id[2] = (char) tvb_get_guint8(tvb, offset + 2);
    vendor_id[3] = (char) tvb_get_guint8(tvb, offset + 3);
    vendor_id[4] = '\0';

    return proto_tree_add_bytes_format_value(tree, hf_attr, tvb, offset, length, NULL,
                                               "%s%08X", vendor_id, serial);
}

/* Attribute 9 (ONU survival time): milliseconds. */
static proto_item *
fmt_onug_onu_survival_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                            guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u milliseconds", raw);
}

/* Attribute 13 (Extended TC-layer options): bit 0 = Annex C PON-ID
 * maintenance, bit 1 = Annex D PLOAM channel enhancements. */
static proto_item *
fmt_onug_extended_tc_layer_options(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                    guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint32 raw = tvb_get_ntohs(tvb, offset);
    char buf[256];
    int pos = 0;

    item = proto_tree_add_uint(tree, hf_attr, tvb, offset, length, raw);

    if (raw & 1) {
        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%sAnnex C PON-ID maintenance",
                           (pos == 0) ? "" : ", ");
    }
    if (raw & 2) {
        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%sAnnex D PLOAM channel enhancements",
                           (pos == 0) ? "" : ", ");
    }
    if (pos == 0) {
        g_snprintf(buf, sizeof(buf), "No supported options");
    }
    proto_item_append_text(item, " (%s)", buf);
    return item;
}

static const omci_attribute_t onug_attrs[16] = {
    { &hf_onug_vendor_id,                 4, NULL },
    { &hf_onug_version,                  14, NULL },
    { &hf_onug_serial_number,             8, fmt_onug_serial_number },
    { &hf_onug_traffic_management_option, 1, NULL },
    { &hf_onug_deprecated,                1, NULL },
    { &hf_onug_battery_backup,            1, NULL },
    { &hf_onug_administrative_state,      1, NULL },
    { &hf_onug_operational_state,         1, NULL },
    { &hf_onug_onu_survival_time,         1, fmt_onug_onu_survival_time },
    { &hf_onug_logical_onu_id,           24, NULL },
    { &hf_onug_logical_password,         12, NULL },
    { &hf_onug_credentials_status,        1, NULL },
    { &hf_onug_extended_tc_layer_options, 2, fmt_onug_extended_tc_layer_options },
};

const omci_attribute_t *
omci_me_onug_attributes(void)
{
    return onug_attrs;
}

void
omci_me_onug_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_onug_vendor_id,
          { "Vendor ID", "omci.onug.vendor_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_version,
          { "Version", "omci.onug.version", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_serial_number,
          { "Serial number", "omci.onug.serial_number", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_traffic_management_option,
          { "Traffic management option", "omci.onug.traffic_management_option", FT_UINT8, BASE_DEC,
            VALS(onug_traffic_mgmt_option), 0x0, NULL, HFILL } },
        { &hf_onug_deprecated,
          { "Deprecated", "omci.onug.deprecated", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_battery_backup,
          { "Battery backup", "omci.onug.battery_backup", FT_UINT8, BASE_DEC,
            VALS(onug_battery_backup), 0x0, NULL, HFILL } },
        { &hf_onug_administrative_state,
          { "Administrative state", "omci.onug.administrative_state", FT_UINT8, BASE_DEC,
            VALS(onug_administrative_state), 0x0, NULL, HFILL } },
        { &hf_onug_operational_state,
          { "Operational state", "omci.onug.operational_state", FT_UINT8, BASE_DEC,
            VALS(onug_operational_state), 0x0, NULL, HFILL } },
        { &hf_onug_onu_survival_time,
          { "ONU survival time", "omci.onug.onu_survival_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_logical_onu_id,
          { "Logical ONU ID", "omci.onug.logical_onu_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_logical_password,
          { "Logical password", "omci.onug.logical_password", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onug_credentials_status,
          { "Credentials status", "omci.onug.credentials_status", FT_UINT8, BASE_DEC,
            VALS(onug_credentials_status), 0x0, NULL, HFILL } },
        { &hf_onug_extended_tc_layer_options,
          { "Extended TC-layer options", "omci.onug.extended_tc_layer_options", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
