/* omci-me-macbridgeportfilterpreassigntable.c
 * Per-attribute dissection for the MAC Bridge Port Filter Preassign Table
 * Managed Entity (class 79).
 */

#include "omci-me.h"

void omci_me_macbridgeportfilterpreassigntable_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportfilterpreassigntable_attributes(void);

static int hf_macbridgeportfilterpreassigntable_ipv4_multicast_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_ipv6_multicast_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_ipv4_broadcast_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_rarp_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_ipx_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_netbeui_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_appletalk_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_bridge_management_information_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_arp_filtering = -1;
static int hf_macbridgeportfilterpreassigntable_pppoe_broadcast_filtering = -1;

static const value_string macbridgeportfilterpreassigntable_action[] = {
    { 0, "Forwarded" },
    { 1, "Filtered" },
    { 0, NULL }
};

static const omci_attribute_t macbridgeportfilterpreassigntable_attrs[16] = {
    { &hf_macbridgeportfilterpreassigntable_ipv4_multicast_filtering,                1, NULL },
    { &hf_macbridgeportfilterpreassigntable_ipv6_multicast_filtering,                1, NULL },
    { &hf_macbridgeportfilterpreassigntable_ipv4_broadcast_filtering,                1, NULL },
    { &hf_macbridgeportfilterpreassigntable_rarp_filtering,                          1, NULL },
    { &hf_macbridgeportfilterpreassigntable_ipx_filtering,                          1, NULL },
    { &hf_macbridgeportfilterpreassigntable_netbeui_filtering,                      1, NULL },
    { &hf_macbridgeportfilterpreassigntable_appletalk_filtering,                    1, NULL },
    { &hf_macbridgeportfilterpreassigntable_bridge_management_information_filtering, 1, NULL },
    { &hf_macbridgeportfilterpreassigntable_arp_filtering,                          1, NULL },
    { &hf_macbridgeportfilterpreassigntable_pppoe_broadcast_filtering,              1, NULL },
};

const omci_attribute_t *
omci_me_macbridgeportfilterpreassigntable_attributes(void)
{
    return macbridgeportfilterpreassigntable_attrs;
}

void
omci_me_macbridgeportfilterpreassigntable_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeportfilterpreassigntable_ipv4_multicast_filtering,
          { "IPv4 multicast filtering", "omci.macbridgeportfilterpreassigntable.ipv4_multicast_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_ipv6_multicast_filtering,
          { "IPv6 multicast filtering", "omci.macbridgeportfilterpreassigntable.ipv6_multicast_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_ipv4_broadcast_filtering,
          { "IPv4 broadcast filtering", "omci.macbridgeportfilterpreassigntable.ipv4_broadcast_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_rarp_filtering,
          { "RARP filtering", "omci.macbridgeportfilterpreassigntable.rarp_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_ipx_filtering,
          { "IPX filtering", "omci.macbridgeportfilterpreassigntable.ipx_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_netbeui_filtering,
          { "NetBEUI filtering", "omci.macbridgeportfilterpreassigntable.netbeui_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_appletalk_filtering,
          { "AppleTalk filtering", "omci.macbridgeportfilterpreassigntable.appletalk_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_bridge_management_information_filtering,
          { "Bridge management information filtering",
            "omci.macbridgeportfilterpreassigntable.bridge_management_information_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_arp_filtering,
          { "ARP filtering", "omci.macbridgeportfilterpreassigntable.arp_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
        { &hf_macbridgeportfilterpreassigntable_pppoe_broadcast_filtering,
          { "PPPoE broadcast filtering", "omci.macbridgeportfilterpreassigntable.pppoe_broadcast_filtering",
            FT_UINT8, BASE_DEC, VALS(macbridgeportfilterpreassigntable_action), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
