/* omci-me-ethernetpmhistorydata3.c
 * Per-attribute dissection for the Ethernet PM History Data 3
 * Managed Entity (class 296).
 */

#include "omci-me.h"

void omci_me_ethernetpmhistorydata3_register(int proto_omci);
const omci_attribute_t *omci_me_ethernetpmhistorydata3_attributes(void);

static int hf_ethernetpmhistorydata3_interval_end_time = -1;
static int hf_ethernetpmhistorydata3_threshold_data_id = -1;
static int hf_ethernetpmhistorydata3_drop_events = -1;
static int hf_ethernetpmhistorydata3_octets = -1;
static int hf_ethernetpmhistorydata3_packets = -1;
static int hf_ethernetpmhistorydata3_broadcast_packets = -1;
static int hf_ethernetpmhistorydata3_multicast_packets = -1;
static int hf_ethernetpmhistorydata3_undersize_packets = -1;
static int hf_ethernetpmhistorydata3_fragments = -1;
static int hf_ethernetpmhistorydata3_jabbers = -1;
static int hf_ethernetpmhistorydata3_packets_64_octets = -1;
static int hf_ethernetpmhistorydata3_packets_65_to_127_octets = -1;
static int hf_ethernetpmhistorydata3_packets_128_to_255_octets = -1;
static int hf_ethernetpmhistorydata3_packets_256_to_511_octets = -1;
static int hf_ethernetpmhistorydata3_packets_512_to_1023_octets = -1;
static int hf_ethernetpmhistorydata3_packets_1024_to_1518_octets = -1;

static const omci_attribute_t ethernetpmhistorydata3_attrs[16] = {
    { &hf_ethernetpmhistorydata3_interval_end_time,             1, NULL },
    { &hf_ethernetpmhistorydata3_threshold_data_id,             2, NULL, TRUE },
    { &hf_ethernetpmhistorydata3_drop_events,                   4, NULL },
    { &hf_ethernetpmhistorydata3_octets,                        4, NULL },
    { &hf_ethernetpmhistorydata3_packets,                       4, NULL },
    { &hf_ethernetpmhistorydata3_broadcast_packets,             4, NULL },
    { &hf_ethernetpmhistorydata3_multicast_packets,             4, NULL },
    { &hf_ethernetpmhistorydata3_undersize_packets,             4, NULL },
    { &hf_ethernetpmhistorydata3_fragments,                     4, NULL },
    { &hf_ethernetpmhistorydata3_jabbers,                       4, NULL },
    { &hf_ethernetpmhistorydata3_packets_64_octets,             4, NULL },
    { &hf_ethernetpmhistorydata3_packets_65_to_127_octets,      4, NULL },
    { &hf_ethernetpmhistorydata3_packets_128_to_255_octets,     4, NULL },
    { &hf_ethernetpmhistorydata3_packets_256_to_511_octets,     4, NULL },
    { &hf_ethernetpmhistorydata3_packets_512_to_1023_octets,    4, NULL },
    { &hf_ethernetpmhistorydata3_packets_1024_to_1518_octets,   4, NULL },
};

const omci_attribute_t *
omci_me_ethernetpmhistorydata3_attributes(void)
{
    return ethernetpmhistorydata3_attrs;
}

void
omci_me_ethernetpmhistorydata3_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ethernetpmhistorydata3_interval_end_time,
          { "Interval end time", "omci.ethernetpmhistorydata3.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_threshold_data_id,
          { "Threshold data 1/2 id", "omci.ethernetpmhistorydata3.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_drop_events,
          { "Drop events", "omci.ethernetpmhistorydata3.drop_events", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_octets,
          { "Octets", "omci.ethernetpmhistorydata3.octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets,
          { "Packets", "omci.ethernetpmhistorydata3.packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_broadcast_packets,
          { "Broadcast packets", "omci.ethernetpmhistorydata3.broadcast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_multicast_packets,
          { "Multicast packets", "omci.ethernetpmhistorydata3.multicast_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_undersize_packets,
          { "Undersize packets", "omci.ethernetpmhistorydata3.undersize_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_fragments,
          { "Fragments", "omci.ethernetpmhistorydata3.fragments", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_jabbers,
          { "Jabbers", "omci.ethernetpmhistorydata3.jabbers", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_64_octets,
          { "Packets 64 octets", "omci.ethernetpmhistorydata3.packets_64_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_65_to_127_octets,
          { "Packets 65 to 127 octets", "omci.ethernetpmhistorydata3.packets_65_to_127_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_128_to_255_octets,
          { "Packets 128 to 255 octets", "omci.ethernetpmhistorydata3.packets_128_to_255_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_256_to_511_octets,
          { "Packets 256 to 511 octets", "omci.ethernetpmhistorydata3.packets_256_to_511_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_512_to_1023_octets,
          { "Packets 512 to 1023 octets", "omci.ethernetpmhistorydata3.packets_512_to_1023_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ethernetpmhistorydata3_packets_1024_to_1518_octets,
          { "Packets 1024 to 1518 octets", "omci.ethernetpmhistorydata3.packets_1024_to_1518_octets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
