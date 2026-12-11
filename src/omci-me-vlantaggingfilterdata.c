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

/* Attribute 1 (VLAN filter list): 24 bytes, up to 12 2-byte TCI entries, of
 * which attribute 3 ("Number of entries") says how many are actually in
 * use - the rest is padding, not data. Go's dissectVLANFilterList() reads
 * that count from a fixed relative offset (packet[offset+25]), i.e.
 * assuming attribute 2 ("Forward operation", 1 byte) immediately follows
 * this attribute and attribute 3 immediately follows that - true whenever
 * all three travel together, which is always the case in a Create request
 * (every one of this ME's set-by-create attributes is 1, 2 and 3) and in
 * practice whenever a Get/Set's mask selects all three together. If
 * attribute 3 isn't reachable there (mask selected attribute 1 without 2
 * and 3), fall back to showing all 12 slots - there's no way to know the
 * real count in that case. */
static proto_item *
fmt_vlantaggingfilterdata_vlan_filter_list(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                            guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    /* Worst case ("; Entry 12: VLAN ID = 4095, Priority = 7, CFI = 1" x12)
     * is ~577 chars; the former 12*40 = 480-byte buffer was too small for
     * that and g_snprintf()'s "sizeof(buf) - pos" would underflow (both
     * size_t) once pos passed sizeof(buf), handing it a huge count and
     * writing past the end of buf - a real stack overflow, not just
     * truncation. Sized with headroom, plus a belt-and-braces bound on pos
     * so a future format-string change can't reopen the underflow. */
    char buf[768];
    size_t pos = 0;
    int i;
    guint32 count_offset = offset + length + 1; /* +length skips this attribute,
                                                  * +1 skips attribute 2 */
    guint8 num_entries;

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);

    if (tvb_reported_length_remaining(tvb, count_offset) >= 1) {
        num_entries = tvb_get_guint8(tvb, count_offset);
        if (num_entries > 12)
            num_entries = 12;
    } else {
        num_entries = 12;
    }

    if (num_entries == 0) {
        proto_item_append_text(item, ": no entries in use");
        return item;
    }

    for (i = 0; i < num_entries && pos < sizeof(buf); i++) {
        guint16 tci = tvb_get_ntohs(tvb, offset + i * 2);
        guint16 vlan_id = tci & 0x0FFF;
        guint8 priority = (tci >> 13) & 0x07;
        guint8 cfi = (tci >> 12) & 0x01;
        int written;

        written = g_snprintf(buf + pos, sizeof(buf) - pos,
                              "%sEntry %d: VLAN ID = %u, Priority = %u, CFI = %u",
                              (i == 0) ? "" : "; ", i + 1, vlan_id, priority, cfi);
        if (written < 0)
            break;
        pos += (size_t) written;
        if (pos >= sizeof(buf))
            pos = sizeof(buf) - 1;
    }
    proto_item_append_text(item, ": %s", buf);
    return item;
}

static const omci_attribute_t vlantaggingfilterdata_attrs[16] = {
    { &hf_vlantaggingfilterdata_vlan_filter_list, 24, fmt_vlantaggingfilterdata_vlan_filter_list, TRUE },
    { &hf_vlantaggingfilterdata_forward_operation, 1, NULL, TRUE },
    { &hf_vlantaggingfilterdata_number_of_entries, 1, NULL, TRUE },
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
