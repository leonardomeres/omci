/* omci-me-anig.c
 * Per-attribute dissection for the ANI-G Managed Entity (class 263).
 *
 * Attribute names, lengths and value semantics are ported from
 * omci_tools/internal/omci/me.go (DissectAniG) and
 * .../internal/definition/manage_entities.go (class 263) and attributes.go
 * (IsEnabled, PiggybackOption, ArcOption maps) - the project's Go tool, not
 * the older Lua dissectors.
 *
 * One deliberate deviation from me.go: attributes 15/16 (Lower/Upper
 * transmit power threshold) are 1-byte fields per the attribute table, but
 * DissectAniG decodes them with BytesToSignedInt(), which only handles
 * 2-byte input and silently returns 0 for anything else - so that function
 * always reports 0.0 dBm for both, regardless of the real byte. This file
 * decodes the real byte instead, as signed (two's complement) / 2.0 dBm,
 * with the same 0xFF "ONU internal policy" sentinel as attributes 11/12 -
 * confirmed against real traffic (711GE.pcap frame 455, a Set request with
 * Lower=0xE0, Upper=0x14): read unsigned this gives Lower=112.0 > Upper=10.0,
 * nonsensical for a lower/upper pair; read signed it gives Lower=-16.0 <
 * Upper=10.0, consistent. See fmt_anig_power_threshold_dbm() below.
 */

#include "omci-me.h"

void omci_me_anig_register(int proto_omci);
const omci_attribute_t *omci_me_anig_attributes(void);

static int hf_anig_sr_indication = -1;
static int hf_anig_total_tcont_number = -1;
static int hf_anig_gem_block_length = -1;
static int hf_anig_piggyback_dba_reporting = -1;
static int hf_anig_deprecated_5 = -1;
static int hf_anig_sf_threshold = -1;
static int hf_anig_sd_threshold = -1;
static int hf_anig_arc = -1;
static int hf_anig_arc_interval = -1;
static int hf_anig_optical_signal_level = -1;
static int hf_anig_lower_optical_threshold = -1;
static int hf_anig_upper_optical_threshold = -1;
static int hf_anig_onu_response_time = -1;
static int hf_anig_transmit_optical_level = -1;
static int hf_anig_lower_transmit_power_threshold = -1;
static int hf_anig_upper_transmit_power_threshold = -1;

static const value_string anig_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string anig_piggyback_option[] = {
    { 0, "Mode 0 only" },
    { 1, "Modes 0 and 1" },
    { 2, "Deprecated" },
    { 3, "Deprecated" },
    { 4, "Piggyback DBA reporting not supported" },
    { 0, NULL }
};

static const value_string anig_arc_option[] = {
    { 0, "No autonomous alarm-reporting" },
    { 1, "Autonomous alarm-reporting" },
    { 0, NULL }
};

/* Attributes 10 (Optical signal level) and 14 (Transmit optical level):
 * signed 16-bit, scaled by 0.002 dBm. */
static proto_item *
fmt_anig_optical_level(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                        guint32 offset, guint16 length, int hf_attr)
{
    gint32 raw = (gint16) tvb_get_ntohs(tvb, offset);
    double dbm = raw * 0.002;
    return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, raw,
                                            "%.3f dBm", dbm);
}

/* Attributes 11/12 (Lower/Upper optical threshold) and, per this file's
 * header comment, 15/16 (Lower/Upper transmit power threshold): unsigned
 * byte, 0xFF is the "selects the ONU's internal policy" sentinel, otherwise
 * the raw value / 2.0 dBm. */
static proto_item *
fmt_anig_threshold_dbm(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                        guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0xFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "Selects ONU's internal policy (0xFF)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%.1f dBm", raw / 2.0);
}

/* Attributes 15/16 (Lower/Upper transmit power threshold): signed byte / 2.0
 * dBm, 0xFF sentinel kept for the same reason as 11/12. Confirmed signed
 * (not unsigned like 11/12) against real traffic: 711GE.pcap frame 455 sets
 * Lower=0xE0, Upper=0x14 together - unsigned gives Lower=112.0 > Upper=10.0
 * (nonsensical for a lower/upper pair), signed gives Lower=-16.0 < Upper=10.0
 * (consistent). omci_tools/internal/omci/me.go decodes these with
 * BytesToSignedInt(), which only accepts 2-byte input and silently returns 0
 * for these 1-byte attributes - always reporting 0.0 dBm regardless of the
 * real byte, which this avoids. */
static proto_item *
fmt_anig_power_threshold_dbm(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                              guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);

    if (raw == 0xFF) {
        return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, (gint8) raw,
                                                "Selects ONU's internal policy (0xFF)");
    }
    gint8 signed_raw = (gint8) raw;
    return proto_tree_add_int_format_value(tree, hf_attr, tvb, offset, length, signed_raw,
                                            "%.1f dBm", signed_raw / 2.0);
}

/* Attribute 13 (ONU response time): unsigned 16-bit nanoseconds, 0 means
 * "not supported". */
static proto_item *
fmt_anig_response_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                        guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "Null, function not supported");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u ns", raw);
}

static const omci_attribute_t anig_attrs[16] = {
    { &hf_anig_sr_indication,                   1, NULL },
    { &hf_anig_total_tcont_number,               2, NULL },
    { &hf_anig_gem_block_length,                 2, NULL },
    { &hf_anig_piggyback_dba_reporting,          1, NULL },
    { &hf_anig_deprecated_5,                     1, NULL },
    { &hf_anig_sf_threshold,                     1, NULL },
    { &hf_anig_sd_threshold,                     1, NULL },
    { &hf_anig_arc,                              1, NULL },
    { &hf_anig_arc_interval,                     1, NULL },
    { &hf_anig_optical_signal_level,             2, fmt_anig_optical_level },
    { &hf_anig_lower_optical_threshold,          1, fmt_anig_threshold_dbm },
    { &hf_anig_upper_optical_threshold,          1, fmt_anig_threshold_dbm },
    { &hf_anig_onu_response_time,                2, fmt_anig_response_time },
    { &hf_anig_transmit_optical_level,           2, fmt_anig_optical_level },
    { &hf_anig_lower_transmit_power_threshold,   1, fmt_anig_power_threshold_dbm },
    { &hf_anig_upper_transmit_power_threshold,   1, fmt_anig_power_threshold_dbm },
};

const omci_attribute_t *
omci_me_anig_attributes(void)
{
    return anig_attrs;
}

void
omci_me_anig_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_anig_sr_indication,
          { "SR indication", "omci.anig.sr_indication", FT_UINT8, BASE_DEC,
            VALS(anig_is_enabled), 0x0, NULL, HFILL } },
        { &hf_anig_total_tcont_number,
          { "Total T-CONT number", "omci.anig.total_tcont_number", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_gem_block_length,
          { "GEM block length", "omci.anig.gem_block_length", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_piggyback_dba_reporting,
          { "Piggyback DBA reporting", "omci.anig.piggyback_dba_reporting", FT_UINT8, BASE_DEC,
            VALS(anig_piggyback_option), 0x0, NULL, HFILL } },
        { &hf_anig_deprecated_5,
          { "Deprecated", "omci.anig.deprecated_5", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_sf_threshold,
          { "SF threshold", "omci.anig.sf_threshold", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_sd_threshold,
          { "SD threshold", "omci.anig.sd_threshold", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_arc,
          { "ARC", "omci.anig.arc", FT_UINT8, BASE_DEC,
            VALS(anig_arc_option), 0x0, NULL, HFILL } },
        { &hf_anig_arc_interval,
          { "ARC interval", "omci.anig.arc_interval", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_optical_signal_level,
          { "Optical signal level", "omci.anig.optical_signal_level", FT_INT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_lower_optical_threshold,
          { "Lower optical threshold", "omci.anig.lower_optical_threshold", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_upper_optical_threshold,
          { "Upper optical threshold", "omci.anig.upper_optical_threshold", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_onu_response_time,
          { "ONU response time", "omci.anig.onu_response_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_transmit_optical_level,
          { "Transmit optical level", "omci.anig.transmit_optical_level", FT_INT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_lower_transmit_power_threshold,
          { "Lower transmit power threshold", "omci.anig.lower_transmit_power_threshold", FT_INT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_anig_upper_transmit_power_threshold,
          { "Upper transmit power threshold", "omci.anig.upper_transmit_power_threshold", FT_INT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
