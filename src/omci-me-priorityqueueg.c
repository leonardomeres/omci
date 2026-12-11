/* omci-me-priorityqueueg.c
 * Per-attribute dissection for the Priority Queue-G Managed Entity
 * (class 277).
 */

#include <math.h>
#include "omci-me.h"

void omci_me_priorityqueueg_register(int proto_omci);
const omci_attribute_t *omci_me_priorityqueueg_attributes(void);
guint omci_me_priorityqueueg_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_priorityqueueg_queue_configuration_option = -1;
static int hf_priorityqueueg_maximum_queue_size = -1;
static int hf_priorityqueueg_allocated_queue_size = -1;
static int hf_priorityqueueg_discard_block_counter_reset_interval = -1;
static int hf_priorityqueueg_threshold_discarded_blocks = -1;
static int hf_priorityqueueg_related_port = -1;
static int hf_priorityqueueg_traffic_scheduler_pointer = -1;
static int hf_priorityqueueg_weight = -1;
static int hf_priorityqueueg_back_pressure_operation = -1;
static int hf_priorityqueueg_back_pressure_time = -1;
static int hf_priorityqueueg_back_pressure_occur_queue_threshold = -1;
static int hf_priorityqueueg_back_pressure_clear_queue_threshold = -1;
static int hf_priorityqueueg_packet_drop_queue_thresholds = -1;
static int hf_priorityqueueg_packet_drop_max_p = -1;
static int hf_priorityqueueg_queue_drop_w_q = -1;
static int hf_priorityqueueg_drop_precedence_colour_marking = -1;

static const value_string priorityqueueg_queue_configuration_option[] = {
    { 0, "Several queues share one buffer of maximum queue size" },
    { 1, "Each queue has an individual buffer of maximum queue size" },
    { 0, NULL }
};

static const value_string priorityqueueg_drop_precedence_colour_mark[] = {
    { 0, "No marking (treat all packets as green)" },
    { 1, "Internal marking (from traffic descriptor ME)" },
    { 2, "DEI [IEEE 802.1ad]" },
    { 3, "PCP 8P0D [IEEE 802.1ad]" },
    { 4, "PCP 7P1D [IEEE 802.1ad]" },
    { 5, "PCP 6P2D [IEEE 802.1ad]" },
    { 6, "PCP 5P3D [IEEE 802.1ad]" },
    { 7, "DSCP AF class [IETF RFC 2597]" },
    { 0, NULL }
};

static proto_item *
fmt_priorityqueueg_bytes(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                          guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes", raw);
}

static proto_item *
fmt_priorityqueueg_milliseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u milliseconds", raw);
}

static proto_item *
fmt_priorityqueueg_microseconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u microseconds", raw);
}

/* Attribute 6 (Related port): slot/port-or-T-CONT/priority. Whether byte 1
 * is a T-CONT (upstream queue) or a UNI port (downstream queue) depends on
 * bit 15 of this ME's own instance number (Go's dissectRelatedPortAttribute
 * takes "instance" as a parameter for exactly this) - not available to a
 * per-attribute formatter here, which only ever receives this attribute's
 * own offset/length. Both interpretations use the same byte position, so
 * it is shown without resolving which one applies. */
static proto_item *
fmt_priorityqueueg_related_port(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint8 slot = tvb_get_guint8(tvb, offset);
    guint8 port_or_tcont = tvb_get_guint8(tvb, offset + 1);
    guint16 priority = tvb_get_ntohs(tvb, offset + 2);
    guint32 raw = tvb_get_ntohl(tvb, offset);

    item = proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "Slot: %u, Port/T-CONT: %u, Priority: %u",
                                              slot, port_or_tcont, priority);
    return item;
}

/* Attribute 13 (Packet drop queue thresholds): 8 bytes, 4 16-bit values. */
static proto_item *
fmt_priorityqueueg_packet_drop_queue_thresholds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                 guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 min_green = tvb_get_ntohs(tvb, offset);
    guint16 max_green = tvb_get_ntohs(tvb, offset + 2);
    guint16 min_yellow = tvb_get_ntohs(tvb, offset + 4);
    guint16 max_yellow = tvb_get_ntohs(tvb, offset + 6);

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": Min Green: %u bytes, Max Green: %u bytes, "
                                  "Min Yellow: %u bytes, Max Yellow: %u bytes",
                            min_green, max_green, min_yellow, max_yellow);
    return item;
}

/* Attribute 14 (Packet drop max_p): 2 bytes, green/yellow, (byte+1)/256. */
static proto_item *
fmt_priorityqueueg_packet_drop_max_p(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint8 green = tvb_get_guint8(tvb, offset);
    guint8 yellow = tvb_get_guint8(tvb, offset + 1);
    double green_max_p = (green + 1) / 256.0;
    double yellow_max_p = (yellow + 1) / 256.0;
    guint32 raw = tvb_get_ntohs(tvb, offset);

    item = proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "Green Packet Max_P: %.4f, Yellow Packet Max_P: %.4f",
                                              green_max_p, yellow_max_p);
    return item;
}

/* Attribute 15 (Queue drop w_q): 1 byte exponent, w_q = 1 / 2^n. */
static proto_item *
fmt_priorityqueueg_queue_drop_w_q(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    double w_q = 1.0 / pow(2.0, (double) raw);

    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "Queue Drop w_q (Averaging Coefficient): %.7f", w_q);
}

static const omci_attribute_t priorityqueueg_attrs[16] = {
    { &hf_priorityqueueg_queue_configuration_option,          1, NULL },
    { &hf_priorityqueueg_maximum_queue_size,                   2, fmt_priorityqueueg_bytes },
    { &hf_priorityqueueg_allocated_queue_size,                 2, fmt_priorityqueueg_bytes },
    { &hf_priorityqueueg_discard_block_counter_reset_interval, 2, fmt_priorityqueueg_milliseconds },
    { &hf_priorityqueueg_threshold_discarded_blocks,           2, fmt_priorityqueueg_bytes },
    { &hf_priorityqueueg_related_port,                         4, fmt_priorityqueueg_related_port },
    { &hf_priorityqueueg_traffic_scheduler_pointer,             2, NULL },
    { &hf_priorityqueueg_weight,                               1, NULL },
    { &hf_priorityqueueg_back_pressure_operation,               2, NULL },
    { &hf_priorityqueueg_back_pressure_time,                    4, fmt_priorityqueueg_microseconds },
    { &hf_priorityqueueg_back_pressure_occur_queue_threshold,   2, NULL },
    { &hf_priorityqueueg_back_pressure_clear_queue_threshold,   2, NULL },
    { &hf_priorityqueueg_packet_drop_queue_thresholds,          8, fmt_priorityqueueg_packet_drop_queue_thresholds },
    { &hf_priorityqueueg_packet_drop_max_p,                     2, fmt_priorityqueueg_packet_drop_max_p },
    { &hf_priorityqueueg_queue_drop_w_q,                        1, fmt_priorityqueueg_queue_drop_w_q },
    { &hf_priorityqueueg_drop_precedence_colour_marking,        1, NULL },
};

const omci_attribute_t *
omci_me_priorityqueueg_attributes(void)
{
    return priorityqueueg_attrs;
}

void
omci_me_priorityqueueg_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_priorityqueueg_queue_configuration_option,
          { "Queue Configuration Option", "omci.priorityqueueg.queue_configuration_option", FT_UINT8, BASE_DEC,
            VALS(priorityqueueg_queue_configuration_option), 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_maximum_queue_size,
          { "Maximum Queue Size", "omci.priorityqueueg.maximum_queue_size", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_allocated_queue_size,
          { "Allocated Queue Size", "omci.priorityqueueg.allocated_queue_size", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_discard_block_counter_reset_interval,
          { "Discard-block Counter Reset Interval", "omci.priorityqueueg.discard_block_counter_reset_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_threshold_discarded_blocks,
          { "Threshold Value For Discarded Blocks Due To Buffer Overflow", "omci.priorityqueueg.threshold_discarded_blocks", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_related_port,
          { "Related Port", "omci.priorityqueueg.related_port", FT_UINT32, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_traffic_scheduler_pointer,
          { "Traffic scheduler pointer", "omci.priorityqueueg.traffic_scheduler_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_weight,
          { "Weight", "omci.priorityqueueg.weight", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_back_pressure_operation,
          { "Back Pressure Operation", "omci.priorityqueueg.back_pressure_operation", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_back_pressure_time,
          { "Back Pressure Time", "omci.priorityqueueg.back_pressure_time", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_back_pressure_occur_queue_threshold,
          { "Back Pressure Occur Queue Threshold", "omci.priorityqueueg.back_pressure_occur_queue_threshold", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_back_pressure_clear_queue_threshold,
          { "Back Pressure Clear Queue Threshold", "omci.priorityqueueg.back_pressure_clear_queue_threshold", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_packet_drop_queue_thresholds,
          { "Packet drop queue thresholds", "omci.priorityqueueg.packet_drop_queue_thresholds", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_packet_drop_max_p,
          { "Packet drop max_p", "omci.priorityqueueg.packet_drop_max_p", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_queue_drop_w_q,
          { "Queue drop w_q", "omci.priorityqueueg.queue_drop_w_q", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_priorityqueueg_drop_precedence_colour_marking,
          { "Drop precedence colour marking", "omci.priorityqueueg.drop_precedence_colour_marking", FT_UINT8, BASE_DEC,
            VALS(priorityqueueg_drop_precedence_colour_mark), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 7 (Traffic scheduler pointer) -> Traffic Scheduler-G (278).
 * Mirrors omci_tools/internal/omci/me.go's DissectPriorityQueue. */
guint
omci_me_priorityqueueg_resolve_pointer(const guint32 raw_attrs[16],
                                        omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[6] == OMCI_RAW_UNSET)
        return 0;

    out[0].target_me_class = 278;
    out[0].target_instance = (guint16) raw_attrs[6];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 7;
    return 1;
}
