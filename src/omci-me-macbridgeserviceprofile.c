/* omci-me-macbridgeserviceprofile.c
 * Per-attribute dissection for the MAC Bridge Service Profile Managed
 * Entity (class 45).
 */

#include "omci-me.h"

void omci_me_macbridgeserviceprofile_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeserviceprofile_attributes(void);

static int hf_macbridgeserviceprofile_spanning_tree_ind = -1;
static int hf_macbridgeserviceprofile_learning_ind = -1;
static int hf_macbridgeserviceprofile_port_bridging_ind = -1;
static int hf_macbridgeserviceprofile_priority = -1;
static int hf_macbridgeserviceprofile_max_age = -1;
static int hf_macbridgeserviceprofile_hello_time = -1;
static int hf_macbridgeserviceprofile_forward_delay = -1;
static int hf_macbridgeserviceprofile_unknown_mac_address_discard = -1;
static int hf_macbridgeserviceprofile_mac_learning_depth = -1;
static int hf_macbridgeserviceprofile_dynamic_filtering_ageing_time = -1;

static const value_string macbridgeserviceprofile_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string macbridgeserviceprofile_forward_bool[] = {
    { 0, "Forward" },
    { 1, "Discard" },
    { 0, NULL }
};

/* Attribute 9 (MAC learning depth): 0 means "no administratively imposed
 * limit". */
static proto_item *
fmt_macbridgeserviceprofile_mac_learning_depth(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "No administratively imposed limit (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t macbridgeserviceprofile_attrs[16] = {
    { &hf_macbridgeserviceprofile_spanning_tree_ind,            1, NULL, TRUE },
    { &hf_macbridgeserviceprofile_learning_ind,                 1, NULL, TRUE },
    { &hf_macbridgeserviceprofile_port_bridging_ind,            1, NULL, TRUE },
    { &hf_macbridgeserviceprofile_priority,                     2, NULL, TRUE },
    { &hf_macbridgeserviceprofile_max_age,                      2, NULL, TRUE },
    { &hf_macbridgeserviceprofile_hello_time,                   2, NULL, TRUE },
    { &hf_macbridgeserviceprofile_forward_delay,                2, NULL, TRUE },
    { &hf_macbridgeserviceprofile_unknown_mac_address_discard,  1, NULL, TRUE },
    { &hf_macbridgeserviceprofile_mac_learning_depth,           1, fmt_macbridgeserviceprofile_mac_learning_depth, TRUE },
    { &hf_macbridgeserviceprofile_dynamic_filtering_ageing_time, 4, NULL },
};

const omci_attribute_t *
omci_me_macbridgeserviceprofile_attributes(void)
{
    return macbridgeserviceprofile_attrs;
}

void
omci_me_macbridgeserviceprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeserviceprofile_spanning_tree_ind,
          { "Spanning tree ind", "omci.macbridgeserviceprofile.spanning_tree_ind", FT_UINT8, BASE_DEC,
            VALS(macbridgeserviceprofile_is_enabled), 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_learning_ind,
          { "Learning ind", "omci.macbridgeserviceprofile.learning_ind", FT_UINT8, BASE_DEC,
            VALS(macbridgeserviceprofile_is_enabled), 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_port_bridging_ind,
          { "Port bridging ind", "omci.macbridgeserviceprofile.port_bridging_ind", FT_UINT8, BASE_DEC,
            VALS(macbridgeserviceprofile_is_enabled), 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_priority,
          { "Priority", "omci.macbridgeserviceprofile.priority", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_max_age,
          { "Max age", "omci.macbridgeserviceprofile.max_age", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_hello_time,
          { "Hello time", "omci.macbridgeserviceprofile.hello_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_forward_delay,
          { "Forward delay", "omci.macbridgeserviceprofile.forward_delay", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_unknown_mac_address_discard,
          { "Unknown MAC address discard", "omci.macbridgeserviceprofile.unknown_mac_address_discard", FT_UINT8, BASE_DEC,
            VALS(macbridgeserviceprofile_forward_bool), 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_mac_learning_depth,
          { "MAC learning depth", "omci.macbridgeserviceprofile.mac_learning_depth", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeserviceprofile_dynamic_filtering_ageing_time,
          { "Dynamic filtering ageing time", "omci.macbridgeserviceprofile.dynamic_filtering_ageing_time", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
