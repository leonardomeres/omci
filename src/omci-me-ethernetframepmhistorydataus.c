/* omci-me-ethernetframepmhistorydataus.c
 * Per-attribute dissection for the Ethernet Frame PM History Data
 * Upstream Managed Entity (class 322).
 */

#include "omci-me.h"

void omci_me_ethernetframepmhistorydataus_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframepmhistorydataus_attributes(void);

static int hf_ethernetframepmhistorydataus_interval_end_time = -1;
static int hf_ethernetframepmhistorydataus_threshold_data_id = -1;
static int hf_ethernetframepmhistorydataus_drop_events = -1;
static int hf_ethernetframepmhistorydataus_octets = -1;
static int hf_ethernetframepmhistorydataus_packets = -1;
static int hf_ethernetframepmhistorydataus_broadcast_packets = -1;
static int hf_ethernetframepmhistorydataus_multicast_packets = -1;
static int hf_ethernetframepmhistorydataus_crc_errored_packets = -1;
static int hf_ethernetframepmhistorydataus_undersize_packets = -1;
static int hf_ethernetframepmhistorydataus_oversize_packets = -1;
static int hf_ethernetframepmhistorydataus_packets_64_octets = -1;
static int hf_ethernetframepmhistorydataus_packets_65_to_127_octets = -1;
static int hf_ethernetframepmhistorydataus_packets_128_to_255_octets = -1;
static int hf_ethernetframepmhistorydataus_packets_256_to_511_octets = -1;
static int hf_ethernetframepmhistorydataus_packets_512_to_1023_octets = -1;
static int hf_ethernetframepmhistorydataus_packets_1024_to_1518_octets = -1;

static const omci_attribute_t ethernetframepmhistorydataus_attrs[16] = {
    { &hf_ethernetframepmhistorydataus_interval_end_time,           1, NULL },
    { &hf_ethernetframepmhistorydataus_threshold_data_id,           2, NULL, TRUE },
    { &hf_ethernetframepmhistorydataus_drop_events,                 4, NULL },
    { &hf_ethernetframepmhistorydataus_octets,                      4, NULL },
    { &hf_ethernetframepmhistorydataus_packets,                     4, NULL },
    { &hf_ethernetframepmhistorydataus_broadcast_packets,           4, NULL },
    { &hf_ethernetframepmhistorydataus_multicast_packets,           4, NULL },
    { &hf_ethernetframepmhistorydataus_crc_errored_packets,         4, NULL },
    { &hf_ethernetframepmhistorydataus_undersize_packets,           4, NULL },
    { &hf_ethernetframepmhistorydataus_oversize_packets,            4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_64_octets,           4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_65_to_127_octets,    4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_128_to_255_octets,   4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_256_to_511_octets,   4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_512_to_1023_octets,  4, NULL },
    { &hf_ethernetframepmhistorydataus_packets_1024_to_1518_octets, 4, NULL },
};

const omci_attribute_t *
omci_me_ethernetframepmhistorydataus_attributes(void)
{
    return ethernetframepmhistorydataus_attrs;
}

void
omci_me_ethernetframepmhistorydataus_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetframepmhistorydataus_interval_end_time,
          { "Interval end time", "omci.ethernetframepmhistorydataus.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetframepmhistorydataus.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_drop_events,
          { "Drop events", "omci.ethernetframepmhistorydataus.drop_events", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_octets,
          { "Octets", "omci.ethernetframepmhistorydataus.octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets,
          { "Packets", "omci.ethernetframepmhistorydataus.packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_broadcast_packets,
          { "Broadcast packets", "omci.ethernetframepmhistorydataus.broadcast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_multicast_packets,
          { "Multicast packets", "omci.ethernetframepmhistorydataus.multicast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_crc_errored_packets,
          { "CRC errored packets", "omci.ethernetframepmhistorydataus.crc_errored_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_undersize_packets,
          { "Undersize packets", "omci.ethernetframepmhistorydataus.undersize_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_oversize_packets,
          { "Oversize packets", "omci.ethernetframepmhistorydataus.oversize_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_64_octets,
          { "Packets 64 octets", "omci.ethernetframepmhistorydataus.packets_64_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_65_to_127_octets,
          { "Packets 65 to 127 octets", "omci.ethernetframepmhistorydataus.packets_65_to_127_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_128_to_255_octets,
          { "Packets 128 to 255 octets", "omci.ethernetframepmhistorydataus.packets_128_to_255_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_256_to_511_octets,
          { "Packets 256 to 511 octets", "omci.ethernetframepmhistorydataus.packets_256_to_511_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_512_to_1023_octets,
          { "Packets 512 to 1023 octets", "omci.ethernetframepmhistorydataus.packets_512_to_1023_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydataus_packets_1024_to_1518_octets,
          { "Packets 1024 to 1518 octets", "omci.ethernetframepmhistorydataus.packets_1024_to_1518_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
