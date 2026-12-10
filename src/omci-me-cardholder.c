/* omci-me-cardholder.c
 * Per-attribute dissection for the Cardholder Managed Entity (class 5).
 *
 * Cardholder has no DissectCardholder function in omci_tools' me.go (only a
 * bare name+length entry in manage_entities.go), so attribute value
 * semantics here are ported from the Lua dissector instead of the usual Go
 * source of truth.
 */

#include "omci-me.h"

void omci_me_cardholder_register(int proto_omci);
const omci_attribute_t *omci_me_cardholder_attributes(void);

static int hf_cardholder_actual_plugin_unit_type = -1;
static int hf_cardholder_expected_plugin_unit_type = -1;
static int hf_cardholder_expected_port_count = -1;
static int hf_cardholder_expected_equipment_id = -1;
static int hf_cardholder_actual_equipment_id = -1;
static int hf_cardholder_protection_profile_pointer = -1;
static int hf_cardholder_invoke_protection_switch = -1;
static int hf_cardholder_alarm_reporting_control = -1;
static int hf_cardholder_arc_interval = -1;

/* Attributes 1/2 (Actual/Expected Plug-in Unit Type): same enumeration as
 * G.988's Circuit Pack "Type" attribute. Values not in the table fall into
 * one of several documented ranges. */
static const value_string cardholder_plugin_unit_type[] = {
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

static const value_string cardholder_invoke_protection_switch[] = {
    { 0, "Release protection switch" },
    { 1, "Operate protection switch, protect cardholder unspecified" },
    { 2, "Operate protection switch, use first protect cardholder" },
    { 3, "Operate protection switch, use second protect cardholder" },
    { 0, NULL }
};

static const value_string cardholder_arc_option[] = {
    { 0, "No autonomous alarm-reporting" },
    { 1, "Autonomous alarm-reporting" },
    { 0, NULL }
};

/* Attributes 1/2 (Actual/Expected Plug-in Unit Type): the table above covers
 * most values; the remaining gaps are documented ranges rather than single
 * values. */
static proto_item *
fmt_cardholder_plugin_unit_type(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                 guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    const char *desc = try_val_to_str(raw, cardholder_plugin_unit_type);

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

static const omci_attribute_t cardholder_attrs[16] = {
    { &hf_cardholder_actual_plugin_unit_type,   1,  fmt_cardholder_plugin_unit_type },
    { &hf_cardholder_expected_plugin_unit_type, 1,  fmt_cardholder_plugin_unit_type },
    { &hf_cardholder_expected_port_count,       1,  NULL },
    { &hf_cardholder_expected_equipment_id,     20, NULL },
    { &hf_cardholder_actual_equipment_id,       20, NULL },
    { &hf_cardholder_protection_profile_pointer, 1, NULL },
    { &hf_cardholder_invoke_protection_switch,   1, NULL },
    { &hf_cardholder_alarm_reporting_control,    1, NULL },
    { &hf_cardholder_arc_interval,               1, NULL },
};

const omci_attribute_t *
omci_me_cardholder_attributes(void)
{
    return cardholder_attrs;
}

void
omci_me_cardholder_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_cardholder_actual_plugin_unit_type,
          { "Actual plug-in unit type", "omci.cardholder.actual_plugin_unit_type", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_expected_plugin_unit_type,
          { "Expected plug-in unit type", "omci.cardholder.expected_plugin_unit_type", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_expected_port_count,
          { "Expected port count", "omci.cardholder.expected_port_count", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_expected_equipment_id,
          { "Expected equipment ID", "omci.cardholder.expected_equipment_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_actual_equipment_id,
          { "Actual equipment ID", "omci.cardholder.actual_equipment_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_protection_profile_pointer,
          { "Protection profile pointer", "omci.cardholder.protection_profile_pointer", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_cardholder_invoke_protection_switch,
          { "Invoke protection switch", "omci.cardholder.invoke_protection_switch", FT_UINT8, BASE_DEC,
            VALS(cardholder_invoke_protection_switch), 0x0, NULL, HFILL } },
        { &hf_cardholder_alarm_reporting_control,
          { "Alarm-reporting control (ARC)", "omci.cardholder.alarm_reporting_control", FT_UINT8, BASE_DEC,
            VALS(cardholder_arc_option), 0x0, NULL, HFILL } },
        { &hf_cardholder_arc_interval,
          { "ARC interval", "omci.cardholder.arc_interval", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
