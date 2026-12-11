/* omci-me-ethernetframeextendedpm.c
 * Per-attribute dissection for the Ethernet Frame Extended PM Managed
 * Entity (class 334, the 32-bit-counter sibling of class 425's "Ethernet
 * Frame Extended PM 64-Bit").
 */

#include "omci-me.h"

void omci_me_ethernetframeextendedpm_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframeextendedpm_attributes(void);

static int hf_ethernetframeextendedpm_interval_end_time = -1;
static int hf_ethernetframeextendedpm_control_block = -1;
static int hf_ethernetframeextendedpm_drop_events = -1;
static int hf_ethernetframeextendedpm_octets = -1;
static int hf_ethernetframeextendedpm_frames = -1;
static int hf_ethernetframeextendedpm_broadcast_frames = -1;
static int hf_ethernetframeextendedpm_multicast_frames = -1;
static int hf_ethernetframeextendedpm_crc_errored_frames = -1;
static int hf_ethernetframeextendedpm_undersize_frames = -1;
static int hf_ethernetframeextendedpm_oversize_frames = -1;
static int hf_ethernetframeextendedpm_frames_64_octets = -1;
static int hf_ethernetframeextendedpm_frames_65_to_127_octets = -1;
static int hf_ethernetframeextendedpm_frames_128_to_255_octets = -1;
static int hf_ethernetframeextendedpm_frames_256_to_511_octets = -1;
static int hf_ethernetframeextendedpm_frames_512_to_1023_octets = -1;
static int hf_ethernetframeextendedpm_frames_1024_to_1518_octets = -1;

/* Attribute 2 (Control block): 16 bytes - threshold data ID, parent ME
 * class/instance, accumulation/TCA disable masks, control fields and a TCI
 * filter, matching Go's parseControlBlock(). */
static proto_item *
fmt_ethernetframeextendedpm_control_block(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 threshold_id = tvb_get_ntohs(tvb, offset);
    guint16 parent_me_class = tvb_get_ntohs(tvb, offset + 2);
    guint16 parent_me_instance = tvb_get_ntohs(tvb, offset + 4);
    guint16 accum_disable = tvb_get_ntohs(tvb, offset + 6);
    guint16 tca_disable = tvb_get_ntohs(tvb, offset + 8);
    guint16 control_fields = tvb_get_ntohs(tvb, offset + 10);
    guint16 tci = tvb_get_ntohs(tvb, offset + 12);
    char buf[768];
    int pos = 0;

    pos += g_snprintf(buf + pos, sizeof(buf) - pos,
        "Threshold Data ID: %u, Parent ME Class: %u, Parent ME Instance: %u, "
        "Accumulation Disable: 0x%04X (%s%s), TCA Disable: 0x%04X (%s), "
        "Control Fields: 0x%04X (%s, Direction: %s%s%s), TCI Filter: 0x%04X",
        threshold_id, parent_me_class, parent_me_instance,
        accum_disable,
        (accum_disable & 0x8000) ? "PM Collection Globally Disabled" : "PM Collection Enabled",
        (accum_disable & 0x0001) ? "; Reset requested" : "",
        tca_disable,
        (tca_disable & 0x8000) ? "TCA Globally Disabled" : "TCA Enabled",
        control_fields,
        (control_fields & 0x0001) ? "Continuous accumulation" : "15-min accumulation mode",
        (control_fields & 0x0002) ? "Downstream" : "Upstream",
        (control_fields & 0x4000) ? "; Filter using P bits in TCI" : "",
        (control_fields & 0x8000) ? "; Filter using VID bits in TCI" : "",
        tci);

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": %s", buf);
    return item;
}

static const omci_attribute_t ethernetframeextendedpm_attrs[16] = {
    { &hf_ethernetframeextendedpm_interval_end_time,          1, NULL },
    { &hf_ethernetframeextendedpm_control_block,             16, fmt_ethernetframeextendedpm_control_block, TRUE },
    { &hf_ethernetframeextendedpm_drop_events,                4, NULL },
    { &hf_ethernetframeextendedpm_octets,                     4, NULL },
    { &hf_ethernetframeextendedpm_frames,                     4, NULL },
    { &hf_ethernetframeextendedpm_broadcast_frames,           4, NULL },
    { &hf_ethernetframeextendedpm_multicast_frames,           4, NULL },
    { &hf_ethernetframeextendedpm_crc_errored_frames,         4, NULL },
    { &hf_ethernetframeextendedpm_undersize_frames,           4, NULL },
    { &hf_ethernetframeextendedpm_oversize_frames,            4, NULL },
    { &hf_ethernetframeextendedpm_frames_64_octets,           4, NULL },
    { &hf_ethernetframeextendedpm_frames_65_to_127_octets,    4, NULL },
    { &hf_ethernetframeextendedpm_frames_128_to_255_octets,   4, NULL },
    { &hf_ethernetframeextendedpm_frames_256_to_511_octets,   4, NULL },
    { &hf_ethernetframeextendedpm_frames_512_to_1023_octets,  4, NULL },
    { &hf_ethernetframeextendedpm_frames_1024_to_1518_octets, 4, NULL },
};

const omci_attribute_t *
omci_me_ethernetframeextendedpm_attributes(void)
{
    return ethernetframeextendedpm_attrs;
}

void
omci_me_ethernetframeextendedpm_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetframeextendedpm_interval_end_time,
          { "Interval end time", "omci.ethernetframeextendedpm.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_control_block,
          { "Control block", "omci.ethernetframeextendedpm.control_block", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_drop_events,
          { "Drop Events", "omci.ethernetframeextendedpm.drop_events", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_octets,
          { "Octets", "omci.ethernetframeextendedpm.octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames,
          { "Frames", "omci.ethernetframeextendedpm.frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_broadcast_frames,
          { "Broadcast frames", "omci.ethernetframeextendedpm.broadcast_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_multicast_frames,
          { "Multicast frames", "omci.ethernetframeextendedpm.multicast_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_crc_errored_frames,
          { "CRC errored frames", "omci.ethernetframeextendedpm.crc_errored_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_undersize_frames,
          { "Undersize frames", "omci.ethernetframeextendedpm.undersize_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_oversize_frames,
          { "Oversize frames", "omci.ethernetframeextendedpm.oversize_frames", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_64_octets,
          { "Frames 64 octets", "omci.ethernetframeextendedpm.frames_64_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_65_to_127_octets,
          { "Frames 65 to 127 octets", "omci.ethernetframeextendedpm.frames_65_to_127_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_128_to_255_octets,
          { "Frames 128 to 255 octets", "omci.ethernetframeextendedpm.frames_128_to_255_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_256_to_511_octets,
          { "Frames 256 to 511 octets", "omci.ethernetframeextendedpm.frames_256_to_511_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_512_to_1023_octets,
          { "Frames 512 to 1023 octets", "omci.ethernetframeextendedpm.frames_512_to_1023_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm_frames_1024_to_1518_octets,
          { "Frames 1024 to 1518 octets", "omci.ethernetframeextendedpm.frames_1024_to_1518_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
