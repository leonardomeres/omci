/* omci-me-vlantaggingfilterdata.c
 * Per-attribute dissection for the VLAN Tagging Filter Data Managed Entity
 * (class 84).
 */

#include "omci-me.h"

void omci_me_vlantaggingfilterdata_register(int proto_omci);
const omci_attribute_t *omci_me_vlantaggingfilterdata_attributes(void);

static int hf_vlantaggingfilterdata_vlan_filter_list = -1;
static int hf_vlantaggingfilterdata_forward_operation = -1;
static int hf_vlantaggingfilterdata_number_of_entries = -1;

static const value_string vlantaggingfilterdata_forward_operation[] = {
    { 0x00, "Tagged: Bridging (a) (no investigation) | Untagged: Bridging (a)" },
    { 0x01, "Tagged: Discarding (c) | Untagged: Bridging (a)" },
    { 0x02, "Tagged: Bridging (a) (no investigation) | Untagged: Discarding (c)" },
    { 0x03, "Tagged: Action (h) (VID investigation) | Untagged: Bridging (a)" },
    { 0x04, "Tagged: Action (h) (VID investigation) | Untagged: Discarding (c)" },
    { 0x05, "Tagged: Action (g) (VID investigation) | Untagged: Bridging (a)" },
    { 0x06, "Tagged: Action (g) (VID investigation) | Untagged: Discarding (c)" },
    { 0x07, "Tagged: Action (h) (user priority investigation) | Untagged: Bridging (a)" },
    { 0x08, "Tagged: Action (h) (user priority investigation) | Untagged: Discarding (c)" },
    { 0x09, "Tagged: Action (g) (user priority investigation) | Untagged: Bridging (a)" },
    { 0x0A, "Tagged: Action (g) (user priority investigation) | Untagged: Discarding (c)" },
    { 0x0B, "Tagged: Action (h) (TCI investigation) | Untagged: Bridging (a)" },
    { 0x0C, "Tagged: Action (h) (TCI investigation) | Untagged: Discarding (c)" },
    { 0x0D, "Tagged: Action (g) (TCI investigation) | Untagged: Bridging (a)" },
    { 0x0E, "Tagged: Action (g) (TCI investigation) | Untagged: Discarding (c)" },
    { 0x0F, "Tagged: Action (h) (VID investigation) | Untagged: Bridging (a)" },
    { 0x10, "Tagged: Action (h) (VID investigation) | Untagged: Discarding (c)" },
    { 0x11, "Tagged: Action (h) (user priority investigation) | Untagged: Bridging (a)" },
    { 0x12, "Tagged: Action (h) (user priority investigation) | Untagged: Discarding (c)" },
    { 0x13, "Tagged: Action (h) (TCI investigation) | Untagged: Bridging (a)" },
    { 0x14, "Tagged: Action (h) (TCI investigation) | Untagged: Discarding (c)" },
    { 0x15, "Tagged: Bridging (a) (no investigation) | Untagged: Discarding (c)" },
    { 0x16, "Tagged: Action (j) (VID investigation) | Untagged: Bridging (a)" },
    { 0x17, "Tagged: Action (j) (VID investigation) | Untagged: Discarding (c)" },
    { 0x18, "Tagged: Action (j) (user priority investigation) | Untagged: Bridging (a)" },
    { 0x19, "Tagged: Action (j) (user priority investigation) | Untagged: Discarding (c)" },
    { 0x1A, "Tagged: Action (j) (TCI investigation) | Untagged: Bridging (a)" },
    { 0x1B, "Tagged: Action (j) (TCI investigation) | Untagged: Discarding (c)" },
    { 0x1C, "Tagged: Action (h) (VID investigation) | Untagged: Bridging (a)" },
    { 0x1D, "Tagged: Action (h) (VID investigation) | Untagged: Discarding (c)" },
    { 0x1E, "Tagged: Action (h) (user priority investigation) | Untagged: Bridging (a)" },
    { 0x1F, "Tagged: Action (h) (user priority investigation) | Untagged: Discarding (c)" },
    { 0x20, "Tagged: Action (h) (TCI investigation) | Untagged: Bridging (a)" },
    { 0x21, "Tagged: Action (h) (TCI investigation) | Untagged: Discarding (c)" },
    { 0, NULL }
};

/* Attribute 1 (VLAN filter list): 24 bytes, up to 12 2-byte TCI entries.
 * Go's dissectVLANFilterList() only decodes as many entries as a
 * "number of entries" value it reads from a fixed relative offset
 * (packet[offset+25]) under the assumption that attribute 3 immediately
 * follows this attribute at a fixed position - true only in a Create
 * request, and not expressible here since this formatter only receives
 * this attribute's own offset/length, never a sibling attribute's value.
 * Instead, all 12 possible entries are always shown; unused trailing
 * entries (all-zero TCI) are real and simply decode as VLAN ID 0. */
static proto_item *
fmt_vlantaggingfilterdata_vlan_filter_list(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                            guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    char buf[12 * 40];
    int pos = 0;
    int i;

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);

    for (i = 0; i < 12; i++) {
        guint16 tci = tvb_get_ntohs(tvb, offset + i * 2);
        guint16 vlan_id = tci & 0x0FFF;
        guint8 priority = (tci >> 13) & 0x07;
        guint8 cfi = (tci >> 12) & 0x01;

        pos += g_snprintf(buf + pos, sizeof(buf) - pos,
                           "%sEntry %d: VLAN ID = %u, Priority = %u, CFI = %u",
                           (i == 0) ? "" : "; ", i + 1, vlan_id, priority, cfi);
    }
    proto_item_append_text(item, ": %s", buf);
    return item;
}

static const omci_attribute_t vlantaggingfilterdata_attrs[16] = {
    { &hf_vlantaggingfilterdata_vlan_filter_list, 24, fmt_vlantaggingfilterdata_vlan_filter_list },
    { &hf_vlantaggingfilterdata_forward_operation, 1, NULL },
    { &hf_vlantaggingfilterdata_number_of_entries, 1, NULL },
};

const omci_attribute_t *
omci_me_vlantaggingfilterdata_attributes(void)
{
    return vlantaggingfilterdata_attrs;
}

void
omci_me_vlantaggingfilterdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_vlantaggingfilterdata_vlan_filter_list,
          { "VLAN filter list", "omci.vlantaggingfilterdata.vlan_filter_list", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_vlantaggingfilterdata_forward_operation,
          { "Forward operation", "omci.vlantaggingfilterdata.forward_operation", FT_UINT8, BASE_HEX,
            VALS(vlantaggingfilterdata_forward_operation), 0x0, NULL, HFILL } },
        { &hf_vlantaggingfilterdata_number_of_entries,
          { "Number of entries", "omci.vlantaggingfilterdata.number_of_entries", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
