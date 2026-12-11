/* omci-me-macbridgeportconfigdata.c
 * Per-attribute dissection for the MAC Bridge Port Configuration Data
 * Managed Entity (class 47).
 */

#include "omci-me.h"

void omci_me_macbridgeportconfigdata_register(int proto_omci);
const omci_attribute_t *omci_me_macbridgeportconfigdata_attributes(void);
guint omci_me_macbridgeportconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                       omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

static int hf_macbridgeportconfigdata_bridge_id_pointer = -1;
static int hf_macbridgeportconfigdata_port_num = -1;
static int hf_macbridgeportconfigdata_tp_type = -1;
static int hf_macbridgeportconfigdata_tp_pointer = -1;
static int hf_macbridgeportconfigdata_port_priority = -1;
static int hf_macbridgeportconfigdata_port_path_cost = -1;
static int hf_macbridgeportconfigdata_port_spanning_tree_ind = -1;
static int hf_macbridgeportconfigdata_deprecated_1 = -1;
static int hf_macbridgeportconfigdata_deprecated_2 = -1;
static int hf_macbridgeportconfigdata_port_mac_address = -1;
static int hf_macbridgeportconfigdata_outbound_td_pointer = -1;
static int hf_macbridgeportconfigdata_inbound_td_pointer = -1;
static int hf_macbridgeportconfigdata_mac_learning_depth = -1;
static int hf_macbridgeportconfigdata_lasp_id_pointer = -1;

static const value_string macbridgeportconfigdata_tp_type[] = {
    { 1,  "Physical path termination point Ethernet UNI" },
    { 2,  "Interworking VCC termination point" },
    { 3,  "IEEE 802.1p mapper service profile" },
    { 4,  "IP host config data or IPv6 host config data" },
    { 5,  "GEM interworking termination point" },
    { 6,  "Multicast GEM interworking termination point" },
    { 7,  "Physical path termination point xDSL UNI part 1" },
    { 8,  "Physical path termination point VDSL UNI" },
    { 9,  "Ethernet flow termination point" },
    { 10, "Reserved" },
    { 11, "Virtual Ethernet interface point (VEIP)" },
    { 12, "Physical path termination point MoCA UNI" },
    { 13, "Ethernet in the first mile (EFM) bonding group" },
    { 0, NULL }
};

static const value_string macbridgeportconfigdata_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

/* Attribute 13 (MAC learning depth): 0 means "no administratively imposed
 * limit". */
static proto_item *
fmt_macbridgeportconfigdata_mac_learning_depth(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                                guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "There is no administratively imposed limit (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t macbridgeportconfigdata_attrs[16] = {
    { &hf_macbridgeportconfigdata_bridge_id_pointer,         2, NULL, TRUE },
    { &hf_macbridgeportconfigdata_port_num,                  1, NULL, TRUE },
    { &hf_macbridgeportconfigdata_tp_type,                   1, NULL, TRUE },
    { &hf_macbridgeportconfigdata_tp_pointer,                2, NULL, TRUE },
    { &hf_macbridgeportconfigdata_port_priority,             2, NULL, TRUE },
    { &hf_macbridgeportconfigdata_port_path_cost,            2, NULL, TRUE },
    { &hf_macbridgeportconfigdata_port_spanning_tree_ind,    1, NULL, TRUE },
    { &hf_macbridgeportconfigdata_deprecated_1,              1, NULL, TRUE },
    { &hf_macbridgeportconfigdata_deprecated_2,              1, NULL, TRUE },
    { &hf_macbridgeportconfigdata_port_mac_address,          6, NULL },
    { &hf_macbridgeportconfigdata_outbound_td_pointer,       2, NULL },
    { &hf_macbridgeportconfigdata_inbound_td_pointer,        2, NULL },
    { &hf_macbridgeportconfigdata_mac_learning_depth,        1, fmt_macbridgeportconfigdata_mac_learning_depth },
    { &hf_macbridgeportconfigdata_lasp_id_pointer,           2, NULL },
};

const omci_attribute_t *
omci_me_macbridgeportconfigdata_attributes(void)
{
    return macbridgeportconfigdata_attrs;
}

void
omci_me_macbridgeportconfigdata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_macbridgeportconfigdata_bridge_id_pointer,
          { "Bridge id pointer", "omci.macbridgeportconfigdata.bridge_id_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_port_num,
          { "Port num", "omci.macbridgeportconfigdata.port_num", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_tp_type,
          { "TP type", "omci.macbridgeportconfigdata.tp_type", FT_UINT8, BASE_DEC,
            VALS(macbridgeportconfigdata_tp_type), 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_tp_pointer,
          { "TP pointer", "omci.macbridgeportconfigdata.tp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_port_priority,
          { "Port priority", "omci.macbridgeportconfigdata.port_priority", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_port_path_cost,
          { "Port path cost", "omci.macbridgeportconfigdata.port_path_cost", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_port_spanning_tree_ind,
          { "Port spanning tree ind", "omci.macbridgeportconfigdata.port_spanning_tree_ind", FT_UINT8, BASE_DEC,
            VALS(macbridgeportconfigdata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_deprecated_1,
          { "Deprecated 1", "omci.macbridgeportconfigdata.deprecated_1", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_deprecated_2,
          { "Deprecated 2", "omci.macbridgeportconfigdata.deprecated_2", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_port_mac_address,
          { "Port MAC address", "omci.macbridgeportconfigdata.port_mac_address", FT_ETHER, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_outbound_td_pointer,
          { "Outbound TD pointer", "omci.macbridgeportconfigdata.outbound_td_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_inbound_td_pointer,
          { "Inbound TD pointer", "omci.macbridgeportconfigdata.inbound_td_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_mac_learning_depth,
          { "MAC learning depth", "omci.macbridgeportconfigdata.mac_learning_depth", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_macbridgeportconfigdata_lasp_id_pointer,
          { "LASP ID pointer", "omci.macbridgeportconfigdata.lasp_id_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (Bridge ID pointer) -> MAC Bridge Service Profile (45);
 * attribute 4 (TP pointer) -> whichever class attribute 3 (TP type) names
 * (134 is retargeted to IPv6 Host Config Data (347) centrally, in
 * omci-relationship.c, when that applies); attributes 11/12 (outbound/
 * inbound TD pointer) -> Traffic Descriptor (280). Mirrors
 * omci_tools/internal/omci/me.go's DissectMacBridgePortConfigData. */
guint
omci_me_macbridgeportconfigdata_resolve_pointer(const guint32 raw_attrs[16],
                                                 omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    static const struct {
        guint8 tp_type;
        guint16 me_class;
        gboolean up;
    } tp_type_map[] = {
        { 1,  11,  TRUE  }, /* PPTP Ethernet UNI */
        { 3,  130, FALSE }, /* 802.1p Mapper Service Profile */
        { 4,  134, TRUE  }, /* IP host config data */
        { 5,  266, FALSE }, /* GEM IW TP */
        { 6,  281, FALSE }, /* Multicast GEM IW TP */
        { 11, 329, TRUE  }, /* VEIP */
    };
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 45;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }

    if (raw_attrs[2] != OMCI_RAW_UNSET && raw_attrs[3] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        guint8 tp_type = (guint8) raw_attrs[2];
        guint i;

        for (i = 0; i < G_N_ELEMENTS(tp_type_map); i++) {
            if (tp_type_map[i].tp_type == tp_type) {
                out[n].target_me_class = tp_type_map[i].me_class;
                out[n].target_instance = (guint16) raw_attrs[3];
                out[n].explicit_pointer = TRUE;
                out[n].direction = tp_type_map[i].up ? OMCI_PTR_DIR_UP : OMCI_PTR_DIR_NONE;
                out[n].source_attr = 4;
                n++;
                break;
            }
        }
    }

    if (raw_attrs[10] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 280;
        out[n].target_instance = (guint16) raw_attrs[10];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 11;
        n++;
    }

    if (raw_attrs[11] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 280;
        out[n].target_instance = (guint16) raw_attrs[11];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 12;
        n++;
    }

    return n;
}
