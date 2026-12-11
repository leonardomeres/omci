/* omci-me-ethernetframepmhistorydatads.c
 * Per-attribute dissection for the Ethernet Frame PM History Data
 * Downstream Managed Entity (class 321).
 */

#include "omci-me.h"

void omci_me_ethernetframepmhistorydatads_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetframepmhistorydatads_attributes(void);

static int hf_ethernetframepmhistorydatads_interval_end_time = -1;
static int hf_ethernetframepmhistorydatads_threshold_data_id = -1;
static int hf_ethernetframepmhistorydatads_drop_events = -1;
static int hf_ethernetframepmhistorydatads_octets = -1;
static int hf_ethernetframepmhistorydatads_packets = -1;
static int hf_ethernetframepmhistorydatads_broadcast_packets = -1;
static int hf_ethernetframepmhistorydatads_multicast_packets = -1;
static int hf_ethernetframepmhistorydatads_crc_errored_packets = -1;
static int hf_ethernetframepmhistorydatads_undersize_packets = -1;
static int hf_ethernetframepmhistorydatads_oversize_packets = -1;
static int hf_ethernetframepmhistorydatads_packets_64_octets = -1;
static int hf_ethernetframepmhistorydatads_packets_65_to_127_octets = -1;
static int hf_ethernetframepmhistorydatads_packets_128_to_255_octets = -1;
static int hf_ethernetframepmhistorydatads_packets_256_to_511_octets = -1;
static int hf_ethernetframepmhistorydatads_packets_512_to_1023_octets = -1;
static int hf_ethernetframepmhistorydatads_packets_1024_to_1518_octets = -1;

static const omci_attribute_t ethernetframepmhistorydatads_attrs[16] = {
    { &hf_ethernetframepmhistorydatads_interval_end_time,           1, NULL },
    { &hf_ethernetframepmhistorydatads_threshold_data_id,           2, NULL, TRUE },
    { &hf_ethernetframepmhistorydatads_drop_events,                 4, NULL },
    { &hf_ethernetframepmhistorydatads_octets,                      4, NULL },
    { &hf_ethernetframepmhistorydatads_packets,                     4, NULL },
    { &hf_ethernetframepmhistorydatads_broadcast_packets,           4, NULL },
    { &hf_ethernetframepmhistorydatads_multicast_packets,           4, NULL },
    { &hf_ethernetframepmhistorydatads_crc_errored_packets,         4, NULL },
    { &hf_ethernetframepmhistorydatads_undersize_packets,           4, NULL },
    { &hf_ethernetframepmhistorydatads_oversize_packets,            4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_64_octets,           4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_65_to_127_octets,    4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_128_to_255_octets,   4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_256_to_511_octets,   4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_512_to_1023_octets,  4, NULL },
    { &hf_ethernetframepmhistorydatads_packets_1024_to_1518_octets, 4, NULL },
};

const omci_attribute_t *
omci_me_ethernetframepmhistorydatads_attributes(void)
{
    return ethernetframepmhistorydatads_attrs;
}

void
omci_me_ethernetframepmhistorydatads_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetframepmhistorydatads_interval_end_time,
          { "Interval end time", "omci.ethernetframepmhistorydatads.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetframepmhistorydatads.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_drop_events,
          { "Drop events", "omci.ethernetframepmhistorydatads.drop_events", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_octets,
          { "Octets", "omci.ethernetframepmhistorydatads.octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets,
          { "Packets", "omci.ethernetframepmhistorydatads.packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_broadcast_packets,
          { "Broadcast packets", "omci.ethernetframepmhistorydatads.broadcast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_multicast_packets,
          { "Multicast packets", "omci.ethernetframepmhistorydatads.multicast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_crc_errored_packets,
          { "CRC errored packets", "omci.ethernetframepmhistorydatads.crc_errored_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_undersize_packets,
          { "Undersize packets", "omci.ethernetframepmhistorydatads.undersize_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_oversize_packets,
          { "Oversize packets", "omci.ethernetframepmhistorydatads.oversize_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_64_octets,
          { "Packets 64 octets", "omci.ethernetframepmhistorydatads.packets_64_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_65_to_127_octets,
          { "Packets 65 to 127 octets", "omci.ethernetframepmhistorydatads.packets_65_to_127_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_128_to_255_octets,
          { "Packets 128 to 255 octets", "omci.ethernetframepmhistorydatads.packets_128_to_255_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_256_to_511_octets,
          { "Packets 256 to 511 octets", "omci.ethernetframepmhistorydatads.packets_256_to_511_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_512_to_1023_octets,
          { "Packets 512 to 1023 octets", "omci.ethernetframepmhistorydatads.packets_512_to_1023_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetframepmhistorydatads_packets_1024_to_1518_octets,
          { "Packets 1024 to 1518 octets", "omci.ethernetframepmhistorydatads.packets_1024_to_1518_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
