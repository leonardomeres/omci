/* omci-me-networkdialplantable.c
 * Per-attribute dissection for the Network Dial Plan Table
 * Managed Entity (class 145).
 */

#include "omci-me.h"

void omci_me_networkdialplantable_register(int proto_omci);
const omci_attribute_t *omci_me_networkdialplantable_attributes(void);

static int hf_networkdialplantable_dial_plan_number = -1;
static int hf_networkdialplantable_dial_plan_table_max_size = -1;
static int hf_networkdialplantable_critical_dial_timeout = -1;
static int hf_networkdialplantable_partial_dial_timeout = -1;
static int hf_networkdialplantable_dial_plan_format = -1;
static int hf_networkdialplantable_dial_plan_table = -1;

static const value_string networkdialplantable_dial_plan_format[] = {
    { 0, "Not defined" },
    { 1, "ITU-T H.248 format with a specific plan (table entries define the dialling plan)" },
    { 2, "NCS format [b-PKT-SP-NCS]" },
    { 3, "Vendor-specific format" },
    { 0, NULL }
};

/* Attributes 3/4 (Critical/Partial dial timeout): plain milliseconds. */
static proto_item *
fmt_networkdialplantable_milliseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                       guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u milliseconds", raw);
}

/* Attribute 6 (Dial plan table): one fixed-format 30-byte entry
 * (ID + Add/Remove action + a null/space padded dial plan token). */
static proto_item *
fmt_networkdialplantable_dial_plan_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                          guint32 offset, guint16 length, int hf_attr)
{
    guint8 id = tvb_get_guint8(tvb, offset);
    guint8 action_raw = tvb_get_guint8(tvb, offset + 1);
    const char *action = (action_raw == 1) ? "Add" : (action_raw == 0) ? "Remove" : "Unknown";
    guint8 *token = tvb_get_string_enc(pinfo->pool, tvb, offset + 2, length - 2, ENC_ASCII);

    return proto_tree_add_bytes_format_value(
        tree, hf_attr, tvb, offset, length, NULL,
        "Dial Plan ID: %u, Action: %s, Dial Plan Token: %s", id, action, token);
}

static const omci_attribute_t networkdialplantable_attrs[16] = {
    { &hf_networkdialplantable_dial_plan_number,         2, NULL },
    { &hf_networkdialplantable_dial_plan_table_max_size, 2, NULL, TRUE },
    { &hf_networkdialplantable_critical_dial_timeout,    2, fmt_networkdialplantable_milliseconds, TRUE },
    { &hf_networkdialplantable_partial_dial_timeout,     2, fmt_networkdialplantable_milliseconds, TRUE },
    { &hf_networkdialplantable_dial_plan_format,         1, NULL, TRUE },
    { &hf_networkdialplantable_dial_plan_table,         30, fmt_networkdialplantable_dial_plan_table },
};

const omci_attribute_t *
omci_me_networkdialplantable_attributes(void)
{
    return networkdialplantable_attrs;
}

void
omci_me_networkdialplantable_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_networkdialplantable_dial_plan_number,
          { "Dial plan number", "omci.networkdialplantable.dial_plan_number", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_networkdialplantable_dial_plan_table_max_size,
          { "Dial plan table max size", "omci.networkdialplantable.dial_plan_table_max_size",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_networkdialplantable_critical_dial_timeout,
          { "Critical dial timeout", "omci.networkdialplantable.critical_dial_timeout", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_networkdialplantable_partial_dial_timeout,
          { "Partial dial timeout", "omci.networkdialplantable.partial_dial_timeout", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_networkdialplantable_dial_plan_format,
          { "Dial plan format", "omci.networkdialplantable.dial_plan_format", FT_UINT8, BASE_DEC,
            VALS(networkdialplantable_dial_plan_format), 0x0, NULL, HFILL } },
        { &hf_networkdialplantable_dial_plan_table,
          { "Dial plan table", "omci.networkdialplantable.dial_plan_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
