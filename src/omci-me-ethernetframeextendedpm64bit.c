/* omci-me-ethernetframeextendedpm64bit.c
 * Per-attribute dissection for the Ethernet Frame Extended PM 64-Bit
 * Managed Entity (class 425).
 */

#include "omci-me.h"

void omci_me_ethernetframeextendedpm64bit_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframeextendedpm64bit_attributes(void);

static int hf_ethernetframeextendedpm64bit_interval_end_time = -1;
static int hf_ethernetframeextendedpm64bit_control_block = -1;
static int hf_ethernetframeextendedpm64bit_drop_events = -1;
static int hf_ethernetframeextendedpm64bit_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames = -1;
static int hf_ethernetframeextendedpm64bit_broadcast_frames = -1;
static int hf_ethernetframeextendedpm64bit_multicast_frames = -1;
static int hf_ethernetframeextendedpm64bit_crc_errored_frames = -1;
static int hf_ethernetframeextendedpm64bit_undersize_frames = -1;
static int hf_ethernetframeextendedpm64bit_oversize_frames = -1;
static int hf_ethernetframeextendedpm64bit_frames_64_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames_65_to_127_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames_128_to_255_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames_256_to_511_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames_512_to_1023_octets = -1;
static int hf_ethernetframeextendedpm64bit_frames_1024_to_1518_octets = -1;

static const omci_attribute_t ethernetframeextendedpm64bit_attrs[16] = {
    { &hf_ethernetframeextendedpm64bit_interval_end_time,            1, NULL },
    { &hf_ethernetframeextendedpm64bit_control_block,                16, NULL, TRUE },
    { &hf_ethernetframeextendedpm64bit_drop_events,                  8, NULL },
    { &hf_ethernetframeextendedpm64bit_octets,                       8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames,                       8, NULL },
    { &hf_ethernetframeextendedpm64bit_broadcast_frames,             8, NULL },
    { &hf_ethernetframeextendedpm64bit_multicast_frames,             8, NULL },
    { &hf_ethernetframeextendedpm64bit_crc_errored_frames,           8, NULL },
    { &hf_ethernetframeextendedpm64bit_undersize_frames,             8, NULL },
    { &hf_ethernetframeextendedpm64bit_oversize_frames,              8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_64_octets,             8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_65_to_127_octets,      8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_128_to_255_octets,     8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_256_to_511_octets,     8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_512_to_1023_octets,    8, NULL },
    { &hf_ethernetframeextendedpm64bit_frames_1024_to_1518_octets,   8, NULL },
};

const omci_attribute_t *
omci_me_ethernetframeextendedpm64bit_attributes(void)
{
    return ethernetframeextendedpm64bit_attrs;
}

void
omci_me_ethernetframeextendedpm64bit_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetframeextendedpm64bit_interval_end_time,
          { "Interval end time", "omci.ethernetframeextendedpm64bit.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_control_block,
          { "Control block", "omci.ethernetframeextendedpm64bit.control_block", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_drop_events,
          { "Drop events", "omci.ethernetframeextendedpm64bit.drop_events", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_octets,
          { "Octets", "omci.ethernetframeextendedpm64bit.octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames,
          { "Frames", "omci.ethernetframeextendedpm64bit.frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_broadcast_frames,
          { "Broadcast frames", "omci.ethernetframeextendedpm64bit.broadcast_frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_multicast_frames,
          { "Multicast frames", "omci.ethernetframeextendedpm64bit.multicast_frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_crc_errored_frames,
          { "CRC errored frames", "omci.ethernetframeextendedpm64bit.crc_errored_frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_undersize_frames,
          { "Undersize frames", "omci.ethernetframeextendedpm64bit.undersize_frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_oversize_frames,
          { "Oversize frames", "omci.ethernetframeextendedpm64bit.oversize_frames", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_64_octets,
          { "Frames 64 octets", "omci.ethernetframeextendedpm64bit.frames_64_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_65_to_127_octets,
          { "Frames 65 to 127 octets", "omci.ethernetframeextendedpm64bit.frames_65_to_127_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_128_to_255_octets,
          { "Frames 128 to 255 octets", "omci.ethernetframeextendedpm64bit.frames_128_to_255_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_256_to_511_octets,
          { "Frames 256 to 511 octets", "omci.ethernetframeextendedpm64bit.frames_256_to_511_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_512_to_1023_octets,
          { "Frames 512 to 1023 octets", "omci.ethernetframeextendedpm64bit.frames_512_to_1023_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframeextendedpm64bit_frames_1024_to_1518_octets,
          { "Frames 1024 to 1518 octets", "omci.ethernetframeextendedpm64bit.frames_1024_to_1518_octets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
