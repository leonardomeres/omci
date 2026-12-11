/* omci-me-gemportpmhistorydata.c
 * Per-attribute dissection for the GEM Port PM History Data
 * Managed Entity (class 267).
 */

#include "omci-me.h"

void omci_me_gemportpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_gemportpmhistorydata_attributes(void);

static int hf_gemportpmhistorydata_interval_end_time = -1;
static int hf_gemportpmhistorydata_threshold_data_id = -1;
static int hf_gemportpmhistorydata_lost_packets = -1;
static int hf_gemportpmhistorydata_misinserted_packets = -1;
static int hf_gemportpmhistorydata_received_packets = -1;
static int hf_gemportpmhistorydata_received_blocks = -1;
static int hf_gemportpmhistorydata_transmitted_blocks = -1;
static int hf_gemportpmhistorydata_impaired_blocks = -1;
static int hf_gemportpmhistorydata_transmitted_packets = -1;

/* Attributes 5-7/9 (Received/Transmitted packets, Received/Transmitted
 * blocks): 40-bit (5-byte) plain unsigned counters, no scaling. Wireshark
 * has no native 40-bit integer field, so this reads the 5 bytes into a
 * 64-bit value for display. */
static proto_item *
fmt_gemportpmhistorydata_counter40(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                    guint32 offset, guint16 length, int hf_attr)
{
    guint64 raw = tvb_get_ntoh40(tvb, offset);
    return proto_tree_add_uint64_format_value(tree, hf_attr, tvb, offset, length, raw,
                                               "%" G_GUINT64_FORMAT, raw);
}

static const omci_attribute_t gemportpmhistorydata_attrs[16] = {
    { &hf_gemportpmhistorydata_interval_end_time,    1, NULL },
    { &hf_gemportpmhistorydata_threshold_data_id,    2, NULL, TRUE },
    { &hf_gemportpmhistorydata_lost_packets,         4, NULL },
    { &hf_gemportpmhistorydata_misinserted_packets,  4, NULL },
    { &hf_gemportpmhistorydata_received_packets,     5, fmt_gemportpmhistorydata_counter40 },
    { &hf_gemportpmhistorydata_received_blocks,      5, fmt_gemportpmhistorydata_counter40 },
    { &hf_gemportpmhistorydata_transmitted_blocks,   5, fmt_gemportpmhistorydata_counter40 },
    { &hf_gemportpmhistorydata_impaired_blocks,      4, NULL },
    { &hf_gemportpmhistorydata_transmitted_packets,  5, fmt_gemportpmhistorydata_counter40 },
};

const omci_attribute_t *
omci_me_gemportpmhistorydata_attributes(void)
{
    return gemportpmhistorydata_attrs;
}

void
omci_me_gemportpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_gemportpmhistorydata_interval_end_time,
          { "Interval end time", "omci.gemportpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.gemportpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_lost_packets,
          { "Lost packets", "omci.gemportpmhistorydata.lost_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_misinserted_packets,
          { "Misinserted packets", "omci.gemportpmhistorydata.misinserted_packets", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_received_packets,
          { "Received packets", "omci.gemportpmhistorydata.received_packets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_received_blocks,
          { "Received blocks", "omci.gemportpmhistorydata.received_blocks", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_transmitted_blocks,
          { "Transmitted blocks", "omci.gemportpmhistorydata.transmitted_blocks", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_impaired_blocks,
          { "Impaired blocks", "omci.gemportpmhistorydata.impaired_blocks", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportpmhistorydata_transmitted_packets,
          { "Transmitted packets", "omci.gemportpmhistorydata.transmitted_packets", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
