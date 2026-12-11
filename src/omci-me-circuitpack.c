/* omci-me-circuitpack.c
 * Per-attribute dissection for the Circuit Pack Managed Entity (class 6).
 */

#include "omci-me.h"

void omci_me_circuitpack_register(int proto_omci);
const omci_attribute_t *omci_me_circuitpack_attributes(void);

static int hf_circuitpack_type = -1;
static int hf_circuitpack_number_of_ports = -1;
static int hf_circuitpack_serial_number = -1;
static int hf_circuitpack_version = -1;
static int hf_circuitpack_vendor_id = -1;
static int hf_circuitpack_administrative_state = -1;
static int hf_circuitpack_operational_state = -1;
static int hf_circuitpack_bridged_or_ip_ind = -1;
static int hf_circuitpack_equipment_id = -1;
static int hf_circuitpack_card_configuration = -1;
static int hf_circuitpack_total_tcont_buffer_number = -1;
static int hf_circuitpack_total_priority_queue_number = -1;
static int hf_circuitpack_total_traffic_scheduler_number = -1;
static int hf_circuitpack_power_shed_override = -1;

/* Attribute 1 (Type): same G.988 enumeration as Cardholder's Actual/Expected
 * Plug-in Unit Type (attributes 1/2 in omci-me-cardholder.c). Duplicated
 * here rather than shared, per this project's one-file-per-ME design (see
 * omci-me.h). */
static const value_string circuitpack_type[] = {
    { 0,  "No LIM (Default value)" },
    { 1,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 2,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 3,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 4,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 5,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 6,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 7,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 8,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 9,  "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 10, "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 11, "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 12, "Various ATM based UNIs (See ITU-T G.983.2)" },
    { 13, "C1.5 (DS1) 1.544 Mbit/s local (T-interface) module" },
    { 14, "C2.0 (E1) 2.048 Mbit/s local (T-interface) module" },
    { 15, "C6.3 (J2) 6.312 Mbit/s local (T-interface) module" },
    { 16, "C-DS1/E1 Configurable DS1/E1 module" },
    { 17, "C-DS1/E1/J1 Configurable DS1/E1/J1 module" },
    { 22, "10BASE-T IEEE 802.3 10BASE-T Ethernet LAN IF" },
    { 23, "100BASE-T IEEE 802.3 100BASE-T Ethernet LAN IF" },
    { 24, "10/100 BASE-T IEEE 802.3 10/100 BASE-T Ethernet LAN IF" },
    { 28, "C1.5 (J1) 1.544 Mbit/s local (T-interface) module" },
    { 32, "POTS" },
    { 33, "ISDN-BRI ISDN basic rate interface (deprecated)" },
    { 34, "Gigabit optical Ethernet" },
    { 35, "xDSL IF" },
    { 36, "SHDSL IF" },
    { 37, "VDSL IF [ITU-T G.993.1]" },
    { 38, "Video service Video module" },
    { 39, "LCT Local craft terminal interface" },
    { 40, "Wireless interface [IEEE 802.11]" },
    { 41, "xDSL/POTS Combination xDSL and POTS interfaces" },
    { 42, "VDSL/POTS Combination VDSL [ITU-T G.993.1] and POTS interfaces" },
    { 43, "Common equipment Circuit packs such as removable power supply modules or ONU controllers" },
    { 44, "Combined video UNI and PON interface" },
    { 45, "Mixed services equipment" },
    { 46, "MoCA" },
    { 47, "IEEE 802.3 10/100/1000 BASE-T LAN Ethernet LAN interface" },
    { 48, "VEIP" },
    { 49, "IEEE 802.3 10G BASE-T Ethernet LAN interface" },
    { 50, "IEEE 802.3 2.5GBASE-T Ethernet LAN interface" },
    { 51, "IEEE 802.3 5GBASE-T Ethernet LAN interface" },
    { 52, "IEEE 802.3 25GBASE-T Ethernet LAN interface" },
    { 53, "IEEE 802.3 40GBASE-T Ethernet LAN interface" },
    { 54, "IEEE 802.3 1000BASE-LX Ethernet optical interface" },
    { 55, "IEEE 802.3 1000BASE-SX Ethernet optical interface" },
    { 56, "IEEE 802.3 10GBASE-SR optical interface" },
    { 57, "IEEE 802.3 10GBASE-LX4 optical interface" },
    { 58, "IEEE 802.3 10GBASE-LRM optical interface" },
    { 59, "IEEE 802.3 10GBASE-LR optical interface" },
    { 60, "IEEE 802.3 10GBASE-ER optical interface" },
    { 61, "IEEE 802.3 10GBASE-SW optical interface" },
    { 62, "IEEE 802.3 10GBASE-LW optical interface" },
    { 63, "IEEE 802.3 10GBASE-EW optical interface" },
    { 64, "IEEE 802.3 25GBASE-SR optical interface" },
    { 65, "IEEE 802.3 40GBASE-SR optical interface" },
    { 66, "IEEE 802.3 40GBASE-LR optical interface" },
    { 67, "IEEE 802.3 40GBASE-ER4 optical interface" },
    { 68, "Any IEEE 802.3 10GBASE-T with XGMII and GMII interface" },
    { 69, "Any IEEE 802.3 10G optical interface" },
    { 70, "Any IEEE 802.3 40G optical interface" },
    { 71, "ITU-T G.9701 G.fast" },
    { 227, "HSP interface with 49.7664 Gbit/s downstream, 49.7664 Gbit/s upstream" },
    { 228, "HSP interface with 49.7664 Gbit/s downstream, 24.8832 Gbit/s upstream" },
    { 229, "HSP interface with 49.7664 Gbit/s downstream, 12.4416 Gbit/s upstream" },
    { 230, "Multi-PON Any ITU-T PON type" },
    { 231, "PtP WDM PON line rate class 1" },
    { 232, "PtP WDM PON line rate class 2" },
    { 233, "PtP WDM PON line rate class 3" },
    { 234, "ITU-T G.989 TWDM-PON interface, 9.95328 G downstream/2.48832 upstream" },
    { 235, "ITU-T G.989 TWDM-PON interface, 9.95328 G downstream/9.95328 upstream" },
    { 236, "ITU-T G.989 TWDM-PON interface, 2.48832 G downstream/2.48832 G upstream" },
    { 237, "XG-PON interface, 10G downstream and 2.488G upstream" },
    { 238, "XG-PON interface, 10G downstream and 10G upstream" },
    { 239, "Mid-span PON reach extender UNI" },
    { 240, "Mid-span PON reach extender ANI" },
    { 241, "Mid-span PON reach extender upstream optical amplifier" },
    { 242, "Mid-span PON 2488/1244 reach extender downstream optical amplifier" },
    { 248, "GPON interface, 2 488 Mbit/s downstream and 1 244 Mbit/s upstream" },
    { 255, "Plug-and-play/Unknown" },
    { 0, NULL }
};

static const value_string circuitpack_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string circuitpack_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string circuitpack_bridged_or_ip_ind[] = {
    { 0, "Bridged" },
    { 1, "IP router" },
    { 2, "Both bridged and IP router functions" },
    { 0, NULL }
};

static const value_string circuitpack_card_configuration[] = {
    { 0, "DS1" },
    { 1, "E1" },
    { 2, "J1" },
    { 0, NULL }
};

/* Attribute 1 (Type): the table above covers most values; the remaining
 * gaps are documented ranges rather than single values (mirrors
 * fmt_cardholder_plugin_unit_type in omci-me-cardholder.c). */
static proto_item *
fmt_circuitpack_type(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                      guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    const char *desc = try_val_to_str(raw, circuitpack_type);

    if (!desc) {
        if (raw >= 25 && raw <= 27)
            desc = "Various non-Ethernet LAN technologies (See ITU-T G.983.2)";
        else if (raw >= 29 && raw <= 31)
            desc = "Various ATM interfaces (See ITU-T G.984.4)";
        else if (raw >= 72 && raw <= 191)
            desc = "Reserved";
        else if (raw >= 192 && raw <= 223)
            desc = "Vendor-specific";
        else if (raw >= 224 && raw <= 226)
            desc = "Reserved";
        else if (raw >= 249 && raw <= 254)
            desc = "G-PON and B-PON interfaces of diverse rates";
        else
            desc = "Unknown";
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", desc);
}

/* Attribute 14 (Power shed override): 32-bit bitmask, one bit per shedable
 * port; 0 means no port is overriding power shedding. */
static proto_item *
fmt_circuitpack_power_shed_override(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                     guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "No ports overriding power shed");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "Power shed override bitmask: 0x%08X", raw);
}

static const omci_attribute_t circuitpack_attrs[16] = {
    { &hf_circuitpack_type,                          1, fmt_circuitpack_type, TRUE },
    { &hf_circuitpack_number_of_ports,                1, NULL },
    { &hf_circuitpack_serial_number,                  8, NULL },
    { &hf_circuitpack_version,                       14, NULL },
    { &hf_circuitpack_vendor_id,                      4, NULL },
    { &hf_circuitpack_administrative_state,           1, NULL, TRUE },
    { &hf_circuitpack_operational_state,              1, NULL },
    { &hf_circuitpack_bridged_or_ip_ind,              1, NULL },
    { &hf_circuitpack_equipment_id,                  20, NULL },
    { &hf_circuitpack_card_configuration,             1, NULL, TRUE },
    { &hf_circuitpack_total_tcont_buffer_number,      1, NULL },
    { &hf_circuitpack_total_priority_queue_number,    1, NULL },
    { &hf_circuitpack_total_traffic_scheduler_number, 1, NULL },
    { &hf_circuitpack_power_shed_override,            4, fmt_circuitpack_power_shed_override },
};

const omci_attribute_t *
omci_me_circuitpack_attributes(void)
{
    return circuitpack_attrs;
}

void
omci_me_circuitpack_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_circuitpack_type,
          { "Type", "omci.circuitpack.type", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_number_of_ports,
          { "Number of ports", "omci.circuitpack.number_of_ports", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_serial_number,
          { "Serial number", "omci.circuitpack.serial_number", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_version,
          { "Version", "omci.circuitpack.version", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_vendor_id,
          { "Vendor id", "omci.circuitpack.vendor_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_administrative_state,
          { "Administrative state", "omci.circuitpack.administrative_state", FT_UINT8, BASE_DEC,
            VALS(circuitpack_administrative_state), 0x0, NULL, HFILL } },
        { &hf_circuitpack_operational_state,
          { "Operational state", "omci.circuitpack.operational_state", FT_UINT8, BASE_DEC,
            VALS(circuitpack_operational_state), 0x0, NULL, HFILL } },
        { &hf_circuitpack_bridged_or_ip_ind,
          { "Bridged or IP Ind", "omci.circuitpack.bridged_or_ip_ind", FT_UINT8, BASE_DEC,
            VALS(circuitpack_bridged_or_ip_ind), 0x0, NULL, HFILL } },
        { &hf_circuitpack_equipment_id,
          { "Equipment id", "omci.circuitpack.equipment_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_card_configuration,
          { "Card configuration", "omci.circuitpack.card_configuration", FT_UINT8, BASE_DEC,
            VALS(circuitpack_card_configuration), 0x0, NULL, HFILL } },
        { &hf_circuitpack_total_tcont_buffer_number,
          { "Total T-CONT buffer number", "omci.circuitpack.total_tcont_buffer_number", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_total_priority_queue_number,
          { "Total priority queue number", "omci.circuitpack.total_priority_queue_number", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_total_traffic_scheduler_number,
          { "Total traffic scheduler number", "omci.circuitpack.total_traffic_scheduler_number", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_circuitpack_power_shed_override,
          { "Power shed override", "omci.circuitpack.power_shed_override", FT_UINT32, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
