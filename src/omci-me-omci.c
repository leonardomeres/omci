/* omci-me-omci.c
 * Per-attribute dissection for the OMCI Managed Entity (class 287).
 *
 * Both attributes are variable-length lists (ME class IDs resp. message
 * type codes) retrieved only via Get Next; the Go source of truth itself
 * only dissects attribute 1, and does so by reading the whole remaining
 * packet rather than respecting a fixed per-attribute length. That framing
 * (chunked Get Next accumulation) is outside what this plugin's generic
 * mask-driven, fixed-length attribute walker supports - same class of gap
 * as Create's implicit attribute ordering. What the walker *can* show,
 * and what is shown here, is the first 2-byte entry of whichever chunk a
 * given response frame carries.
 */

#include "omci-me.h"

void omci_me_omci_register(int proto_omci);
const omci_attribute_t *omci_me_omci_attributes(void);

static int hf_omci_omci_me_type_table = -1;
static int hf_omci_omci_message_type_table = -1;

#include "omci-me-class-names.inc"

static const value_string omci_omci_message_type_names[] = {
    { 4,  "Create" },
    { 5,  "Create Complete Connection" },
    { 6,  "Delete" },
    { 7,  "Delete Complete Connection" },
    { 8,  "Set" },
    { 9,  "Get" },
    { 10, "Get Complete Connection" },
    { 11, "Get All Alarms" },
    { 12, "Get All Alarms Next" },
    { 13, "MIB Upload" },
    { 14, "MIB Upload Next" },
    { 15, "MIB Reset" },
    { 16, "Alarm" },
    { 17, "Attribute Value Change" },
    { 18, "Test" },
    { 19, "Start Software Download" },
    { 20, "Download Section" },
    { 21, "End Software Download" },
    { 22, "Activate Software" },
    { 23, "Commit Software" },
    { 24, "Synchronize Time" },
    { 25, "Reboot" },
    { 26, "Get Next" },
    { 27, "Test Result" },
    { 28, "Get Current Data" },
    { 29, "Set Table" },
    { 0, NULL }
};

/* Attribute 1 (ME type table): first ME class ID of the current chunk. */
static proto_item *
fmt_omci_omci_me_type_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                             guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(
        tree, hf_attr, tvb, offset, length, raw,
        "%u - %s (first entry of this chunk only)",
        raw, val_to_str_const(raw, omci_me_class_names, "Unknown/vendor-specific"));
}

/* Attribute 2 (Message type table): first message type code of the chunk. */
static proto_item *
fmt_omci_omci_message_type_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                  guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(
        tree, hf_attr, tvb, offset, length, raw,
        "%u - %s (first entry of this chunk only)",
        raw, val_to_str_const(raw, omci_omci_message_type_names, "Unknown"));
}

static const omci_attribute_t omci_omci_attrs[16] = {
    { &hf_omci_omci_me_type_table,      2, fmt_omci_omci_me_type_table },
    { &hf_omci_omci_message_type_table, 2, fmt_omci_omci_message_type_table },
};

const omci_attribute_t *
omci_me_omci_attributes(void)
{
    return omci_omci_attrs;
}

void
omci_me_omci_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_omci_omci_me_type_table,
          { "ME type table", "omci.omci.me_type_table", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_omci_omci_message_type_table,
          { "Message type table", "omci.omci.message_type_table", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
