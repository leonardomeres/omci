/* omci-me-dot1ratelimiter.c
 * Per-attribute dissection for the Dot1 Rate Limiter Managed Entity
 * (class 298).
 */

#include "omci-me.h"

void omci_me_dot1ratelimiter_register(int proto_omci);
const omci_attribute_t *omci_me_dot1ratelimiter_attributes(void);

static int hf_dot1ratelimiter_parent_me_pointer = -1;
static int hf_dot1ratelimiter_tp_type = -1;
static int hf_dot1ratelimiter_upstream_unicast_flood_rate_pointer = -1;
static int hf_dot1ratelimiter_upstream_broadcast_rate_pointer = -1;
static int hf_dot1ratelimiter_upstream_multicast_payload_rate_pointer = -1;

static const value_string dot1ratelimiter_tp_type[] = {
    { 1, "MAC Bridge Service Profile" },
    { 2, "IEEE 802.1p mapper service profile" },
    { 0, NULL }
};

/* Attributes 3/4/5 (Upstream unicast flood/broadcast/multicast payload rate
 * pointer): a Traffic Descriptor pointer, where 0 or 0xFFFF means "no
 * administrative limit" rather than a real pointer. */
static proto_item *
fmt_dot1ratelimiter_rate_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                  guint32 offset, guint16 length, int hf_attr)
{
    guint16 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0 || raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No administrative limit (0x%04X)", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u", raw);
}

static const omci_attribute_t dot1ratelimiter_attrs[16] = {
    { &hf_dot1ratelimiter_parent_me_pointer,                       2, NULL, TRUE },
    { &hf_dot1ratelimiter_tp_type,                                 1, NULL, TRUE },
    { &hf_dot1ratelimiter_upstream_unicast_flood_rate_pointer,     2, fmt_dot1ratelimiter_rate_pointer, TRUE },
    { &hf_dot1ratelimiter_upstream_broadcast_rate_pointer,         2, fmt_dot1ratelimiter_rate_pointer, TRUE },
    { &hf_dot1ratelimiter_upstream_multicast_payload_rate_pointer, 2, fmt_dot1ratelimiter_rate_pointer, TRUE },
};

const omci_attribute_t *
omci_me_dot1ratelimiter_attributes(void)
{
    return dot1ratelimiter_attrs;
}

void
omci_me_dot1ratelimiter_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_dot1ratelimiter_parent_me_pointer,
          { "Parent ME pointer", "omci.dot1ratelimiter.parent_me_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1ratelimiter_tp_type,
          { "TP type", "omci.dot1ratelimiter.tp_type", FT_UINT8, BASE_DEC,
            VALS(dot1ratelimiter_tp_type), 0x0, NULL, HFILL } },
        { &hf_dot1ratelimiter_upstream_unicast_flood_rate_pointer,
          { "Upstream unicast flood rate pointer", "omci.dot1ratelimiter.upstream_unicast_flood_rate_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1ratelimiter_upstream_broadcast_rate_pointer,
          { "Upstream broadcast rate pointer", "omci.dot1ratelimiter.upstream_broadcast_rate_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_dot1ratelimiter_upstream_multicast_payload_rate_pointer,
          { "Upstream multicast payload rate pointer",
            "omci.dot1ratelimiter.upstream_multicast_payload_rate_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
