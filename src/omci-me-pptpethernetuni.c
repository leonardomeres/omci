/* omci-me-pptpethernetuni.c
 * Per-attribute dissection for the PPTP Ethernet UNI Managed Entity
 * (class 11).
 */

#include "omci-me.h"

void omci_me_pptpethernetuni_register(int proto_omci);
const omci_attribute_t *omci_me_pptpethernetuni_attributes(void);

static int hf_pptpethernetuni_expected_type = -1;
static int hf_pptpethernetuni_sensed_type = -1;
static int hf_pptpethernetuni_auto_detection_configuration = -1;
static int hf_pptpethernetuni_ethernet_loopback_configuration = -1;
static int hf_pptpethernetuni_administrative_state = -1;
static int hf_pptpethernetuni_operational_state = -1;
static int hf_pptpethernetuni_configuration_ind = -1;
static int hf_pptpethernetuni_max_frame_size = -1;
static int hf_pptpethernetuni_dte_or_dce = -1;
static int hf_pptpethernetuni_pause_time = -1;
static int hf_pptpethernetuni_bridged_or_ip_ind = -1;
static int hf_pptpethernetuni_arc = -1;
static int hf_pptpethernetuni_arc_interval = -1;
static int hf_pptpethernetuni_pppoe_filter = -1;
static int hf_pptpethernetuni_power_control = -1;
static int hf_pptpethernetuni_disable_packet_based_time_sync = -1;

/* Same table as circuitpack_type[] in omci-me-circuitpack.c (G.988 "Plug and
 * play unit type"); duplicated per this project's convention of not sharing
 * value_string tables via extern across files. */
static const value_string pptpethernetuni_plugin_unit_type[] = {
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

static const value_string pptpethernetuni_auto_detection_config[] = {
    { 0x00, "Auto | Auto" },
    { 0x01, "10 Mbit/s only | Full duplex only" },
    { 0x02, "100 Mbit/s only | Full duplex only" },
    { 0x03, "1000 Mbit/s only | Full duplex only" },
    { 0x04, "Auto | Full duplex only" },
    { 0x05, "10Gb/s only | Full duplex only" },
    { 0x06, "2.5Gb/s only | Full duplex only" },
    { 0x07, "5Gb/s only | Full duplex only" },
    { 0x08, "25Gb/s only | Full duplex only" },
    { 0x09, "40Gb/s only | Full duplex only" },
    { 0x10, "10 Mbit/s only | Auto" },
    { 0x11, "10 Mbit/s only | Half duplex only" },
    { 0x12, "100 Mbit/s only | Half duplex only" },
    { 0x13, "1000 Mbit/s only | Half duplex only" },
    { 0x14, "Auto | Half duplex only" },
    { 0x20, "1000 Mbit/s only | Auto" },
    { 0x30, "100 Mbit/s only | Auto" },
    { 0, NULL }
};

static const value_string pptpethernetuni_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string pptpethernetuni_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string pptpethernetuni_configuration_ind[] = {
    { 0x01, "10BASE-T full duplex" },
    { 0x02, "100BASE-T full duplex" },
    { 0x03, "Gigabit Ethernet full duplex" },
    { 0x04, "10Gb/s Ethernet full duplex" },
    { 0x05, "2.5Gb/s Ethernet full duplex" },
    { 0x06, "5Gb/s Ethernet full duplex" },
    { 0x07, "25Gb/s Ethernet full duplex" },
    { 0x08, "40Gb/s Ethernet full duplex" },
    { 0x11, "10BASE-T half duplex" },
    { 0x12, "100BASE-T half duplex" },
    { 0x13, "Gigabit Ethernet half duplex" },
    { 0, NULL }
};

static const value_string pptpethernetuni_dte_or_dce[] = {
    { 0, "DCE or MDI-X (default)" },
    { 1, "DTE or MDI" },
    { 2, "Automatic selection" },
    { 0, NULL }
};

static const value_string pptpethernetuni_bridged_or_ip_ind[] = {
    { 0, "Bridged (0)" },
    { 1, "IP router (1)" },
    { 2, "Depends on the parent circuit pack" },
    { 0, NULL }
};

static const value_string pptpethernetuni_arc_option[] = {
    { 0, "No autonomous alarm-reporting" },
    { 1, "Autonomous alarm-reporting" },
    { 0, NULL }
};

static const value_string pptpethernetuni_pppoe_filter[] = {
    { 0, "Allows packets of all types (0)" },
    { 1, "Discards everything but PPPoE packets (1)" },
    { 0, NULL }
};

static const value_string pptpethernetuni_power_control[] = {
    { 0, "PoE Disabled (0)" },
    { 1, "PoE Enabled (1)" },
    { 0, NULL }
};

/* Attribute 1 (Expected type): 0 means "Autosense", unlike attribute 2
 * (Sensed type) where 0 is a real table entry ("No LIM"). */
static proto_item *
fmt_pptpethernetuni_expected_type(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Autosense (0)");
    }
    const char *desc = try_val_to_str(raw, pptpethernetuni_plugin_unit_type);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%s", desc ? desc : "Reserved/Unknown");
}

/* Attribute 4 (Ethernet loopback configuration): only 0 and 3 are defined. */
static proto_item *
fmt_pptpethernetuni_loopback_config(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                     guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "No loopback (0)");
    }
    if (raw == 3) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Loopback 3 (3)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "Invalid value (%u)", raw);
}

/* Attribute 8 (Max frame size): plain byte count. */
static proto_item *
fmt_pptpethernetuni_max_frame_size(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                    guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes", raw);
}

static const omci_attribute_t pptpethernetuni_attrs[16] = {
    { &hf_pptpethernetuni_expected_type,                   1, fmt_pptpethernetuni_expected_type },
    { &hf_pptpethernetuni_sensed_type,                      1, NULL },
    { &hf_pptpethernetuni_auto_detection_configuration,     1, NULL },
    { &hf_pptpethernetuni_ethernet_loopback_configuration,  1, fmt_pptpethernetuni_loopback_config },
    { &hf_pptpethernetuni_administrative_state,             1, NULL },
    { &hf_pptpethernetuni_operational_state,                1, NULL },
    { &hf_pptpethernetuni_configuration_ind,                1, NULL },
    { &hf_pptpethernetuni_max_frame_size,                   2, fmt_pptpethernetuni_max_frame_size },
    { &hf_pptpethernetuni_dte_or_dce,                       1, NULL },
    { &hf_pptpethernetuni_pause_time,                       2, NULL },
    { &hf_pptpethernetuni_bridged_or_ip_ind,                1, NULL },
    { &hf_pptpethernetuni_arc,                              1, NULL },
    { &hf_pptpethernetuni_arc_interval,                     1, NULL },
    { &hf_pptpethernetuni_pppoe_filter,                     1, NULL },
    { &hf_pptpethernetuni_power_control,                    1, NULL },
    { &hf_pptpethernetuni_disable_packet_based_time_sync,   1, NULL },
};

const omci_attribute_t *
omci_me_pptpethernetuni_attributes(void)
{
    return pptpethernetuni_attrs;
}

void
omci_me_pptpethernetuni_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_pptpethernetuni_expected_type,
          { "Expected type", "omci.pptpethernetuni.expected_type", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_sensed_type,
          { "Sensed type", "omci.pptpethernetuni.sensed_type", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_plugin_unit_type), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_auto_detection_configuration,
          { "Auto detection configuration", "omci.pptpethernetuni.auto_detection_configuration", FT_UINT8, BASE_HEX,
            VALS(pptpethernetuni_auto_detection_config), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_ethernet_loopback_configuration,
          { "Ethernet loopback configuration", "omci.pptpethernetuni.ethernet_loopback_configuration", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_administrative_state,
          { "Administrative state", "omci.pptpethernetuni.administrative_state", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_administrative_state), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_operational_state,
          { "Operational state", "omci.pptpethernetuni.operational_state", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_operational_state), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_configuration_ind,
          { "Configuration Ind", "omci.pptpethernetuni.configuration_ind", FT_UINT8, BASE_HEX,
            VALS(pptpethernetuni_configuration_ind), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_max_frame_size,
          { "Max frame size", "omci.pptpethernetuni.max_frame_size", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_dte_or_dce,
          { "DTE or DCE", "omci.pptpethernetuni.dte_or_dce", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_dte_or_dce), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_pause_time,
          { "Pause time", "omci.pptpethernetuni.pause_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_bridged_or_ip_ind,
          { "Bridged or IP Ind", "omci.pptpethernetuni.bridged_or_ip_ind", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_bridged_or_ip_ind), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_arc,
          { "ARC", "omci.pptpethernetuni.arc", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_arc_option), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_arc_interval,
          { "ARC interval", "omci.pptpethernetuni.arc_interval", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_pppoe_filter,
          { "PPPoE filter", "omci.pptpethernetuni.pppoe_filter", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_pppoe_filter), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_power_control,
          { "Power control", "omci.pptpethernetuni.power_control", FT_UINT8, BASE_DEC,
            VALS(pptpethernetuni_power_control), 0x0, NULL, HFILL } },
        { &hf_pptpethernetuni_disable_packet_based_time_sync,
          { "Disable packet-based time synchronization", "omci.pptpethernetuni.disable_packet_based_time_sync", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
