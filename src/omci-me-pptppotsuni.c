/* omci-me-pptppotsuni.c
 * Per-attribute dissection for the Physical Path Termination Point POTS UNI
 * Managed Entity (class 53).
 */

#include "omci-me.h"

void omci_me_pptppotsuni_register(int proto_omci);
const omci_attribute_t *omci_me_pptppotsuni_attributes(void);

static int hf_pptppotsuni_administrative_state = -1;
static int hf_pptppotsuni_deprecated = -1;
static int hf_pptppotsuni_arc = -1;
static int hf_pptppotsuni_arc_interval = -1;
static int hf_pptppotsuni_impedance = -1;
static int hf_pptppotsuni_transmission_path = -1;
static int hf_pptppotsuni_rx_gain = -1;
static int hf_pptppotsuni_tx_gain = -1;
static int hf_pptppotsuni_operational_state = -1;
static int hf_pptppotsuni_hook_state = -1;
static int hf_pptppotsuni_pots_holdover_time = -1;
static int hf_pptppotsuni_nominal_feed_voltage = -1;
static int hf_pptppotsuni_loss_of_softswitch = -1;

static const value_string pptppotsuni_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string pptppotsuni_arc_option[] = {
    { 0, "No autonomous alarm-reporting" },
    { 1, "Autonomous alarm-reporting" },
    { 0, NULL }
};

static const value_string pptppotsuni_impedance[] = {
    { 0, "600 Ohm" },
    { 1, "900 Ohm" },
    { 2, "C1=150 nF, R1=750 Ohm, R2=270 Ohm" },
    { 3, "C1=115 nF, R1=820 Ohm, R2=220 Ohm" },
    { 4, "C1=230 nF, R1=1050 Ohm, R2=320 Ohm" },
    { 0, NULL }
};

static const value_string pptppotsuni_transmission_path[] = {
    { 0, "Full-time on-hook transmission" },
    { 1, "Part-time on-hook transmission" },
    { 0, NULL }
};

static const value_string pptppotsuni_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

static const value_string pptppotsuni_hook_state[] = {
    { 0, "On hook" },
    { 1, "Off hook" },
    { 0, NULL }
};

static const value_string pptppotsuni_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

/* Attributes 7/8 (Rx gain / Tx gain): signed byte, scaled by 0.1 dB. */
static proto_item *
fmt_pptppotsuni_gain(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                      guint32 offset, guint16 length, int hf_attr)
{
    gint8 raw = (gint8) tvb_get_guint8(tvb, offset);
    double dB = raw / 10.0;
    return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, raw,
                                            "%.1f dB", dB);
}

/* Attribute 11 (POTS holdover time): unsigned 16-bit seconds. */
static proto_item *
fmt_pptppotsuni_holdover_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                               guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u seconds", raw);
}

/* Attribute 12 (Nominal feed voltage): unsigned byte, volts. */
static proto_item *
fmt_pptppotsuni_feed_voltage(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                              guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u V", raw);
}

static const omci_attribute_t pptppotsuni_attrs[16] = {
    { &hf_pptppotsuni_administrative_state, 1, NULL },
    { &hf_pptppotsuni_deprecated,           2, NULL },
    { &hf_pptppotsuni_arc,                  1, NULL },
    { &hf_pptppotsuni_arc_interval,         1, NULL },
    { &hf_pptppotsuni_impedance,            1, NULL },
    { &hf_pptppotsuni_transmission_path,    1, NULL },
    { &hf_pptppotsuni_rx_gain,              1, fmt_pptppotsuni_gain },
    { &hf_pptppotsuni_tx_gain,              1, fmt_pptppotsuni_gain },
    { &hf_pptppotsuni_operational_state,    1, NULL },
    { &hf_pptppotsuni_hook_state,           1, NULL },
    { &hf_pptppotsuni_pots_holdover_time,   2, fmt_pptppotsuni_holdover_time },
    { &hf_pptppotsuni_nominal_feed_voltage, 1, fmt_pptppotsuni_feed_voltage },
    { &hf_pptppotsuni_loss_of_softswitch,   1, NULL },
};

const omci_attribute_t *
omci_me_pptppotsuni_attributes(void)
{
    return pptppotsuni_attrs;
}

void
omci_me_pptppotsuni_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_pptppotsuni_administrative_state,
          { "Administrative state", "omci.pptppotsuni.administrative_state", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_administrative_state), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_deprecated,
          { "Deprecated", "omci.pptppotsuni.deprecated", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_arc,
          { "ARC", "omci.pptppotsuni.arc", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_arc_option), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_arc_interval,
          { "ARC interval", "omci.pptppotsuni.arc_interval", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_impedance,
          { "Impedance", "omci.pptppotsuni.impedance", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_impedance), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_transmission_path,
          { "Transmission path", "omci.pptppotsuni.transmission_path", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_transmission_path), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_rx_gain,
          { "Rx gain", "omci.pptppotsuni.rx_gain", FT_INT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_tx_gain,
          { "Tx gain", "omci.pptppotsuni.tx_gain", FT_INT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_operational_state,
          { "Operational state", "omci.pptppotsuni.operational_state", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_operational_state), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_hook_state,
          { "Hook state", "omci.pptppotsuni.hook_state", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_hook_state), 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_pots_holdover_time,
          { "POTS holdover time", "omci.pptppotsuni.pots_holdover_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_nominal_feed_voltage,
          { "Nominal feed voltage", "omci.pptppotsuni.nominal_feed_voltage", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_pptppotsuni_loss_of_softswitch,
          { "Loss of softswitch", "omci.pptppotsuni.loss_of_softswitch", FT_UINT8, BASE_DEC,
            VALS(pptppotsuni_is_enabled), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
