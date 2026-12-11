/* omci-me-rtpprofiledata.c
 * Per-attribute dissection for the RTP Profile Data
 * Managed Entity (class 143).
 */

#include "omci-me.h"

void omci_me_rtpprofiledata_register(int proto_omci);
guint omci_me_rtpprofiledata_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_rtpprofiledata_attributes(void);

static int hf_rtpprofiledata_local_port_min = -1;
static int hf_rtpprofiledata_local_port_max = -1;
static int hf_rtpprofiledata_dscp_mark = -1;
static int hf_rtpprofiledata_piggyback_events = -1;
static int hf_rtpprofiledata_tone_events = -1;
static int hf_rtpprofiledata_dtmf_events = -1;
static int hf_rtpprofiledata_cas_events = -1;
static int hf_rtpprofiledata_ip_host_config_pointer = -1;

static const value_string rtpprofiledata_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

/* Attribute 2 (Local port max): 0 = equal to Local port min. */
static proto_item *
fmt_rtpprofiledata_local_port_max(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "0 (Equal to Local Port min)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 3 (DSCP mark): 0x2E = Expedited forwarding. */
static proto_item *
fmt_rtpprofiledata_dscp_mark(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                              guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    if (raw == 0x2E) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "0x2E. Expedited forwarding");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t rtpprofiledata_attrs[16] = {
    { &hf_rtpprofiledata_local_port_min,        2, NULL, TRUE },
    { &hf_rtpprofiledata_local_port_max,        2, fmt_rtpprofiledata_local_port_max, TRUE },
    { &hf_rtpprofiledata_dscp_mark,              1, fmt_rtpprofiledata_dscp_mark, TRUE },
    { &hf_rtpprofiledata_piggyback_events,      1, NULL, TRUE },
    { &hf_rtpprofiledata_tone_events,           1, NULL, TRUE },
    { &hf_rtpprofiledata_dtmf_events,           1, NULL, TRUE },
    { &hf_rtpprofiledata_cas_events,            1, NULL, TRUE },
    { &hf_rtpprofiledata_ip_host_config_pointer, 2, NULL },
};

const omci_attribute_t *
omci_me_rtpprofiledata_attributes(void)
{
    return rtpprofiledata_attrs;
}

void
omci_me_rtpprofiledata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_rtpprofiledata_local_port_min,
          { "Local port min", "omci.rtpprofiledata.local_port_min", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_local_port_max,
          { "Local port max", "omci.rtpprofiledata.local_port_max", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_dscp_mark,
          { "DSCP mark", "omci.rtpprofiledata.dscp_mark", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_piggyback_events,
          { "Piggyback events", "omci.rtpprofiledata.piggyback_events", FT_UINT8, BASE_DEC,
            VALS(rtpprofiledata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_tone_events,
          { "Tone events", "omci.rtpprofiledata.tone_events", FT_UINT8, BASE_DEC,
            VALS(rtpprofiledata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_dtmf_events,
          { "DTMF events", "omci.rtpprofiledata.dtmf_events", FT_UINT8, BASE_DEC,
            VALS(rtpprofiledata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_cas_events,
          { "CAS events", "omci.rtpprofiledata.cas_events", FT_UINT8, BASE_DEC,
            VALS(rtpprofiledata_is_enabled), 0x0, NULL, HFILL } },
        { &hf_rtpprofiledata_ip_host_config_pointer,
          { "IP host config pointer", "omci.rtpprofiledata.ip_host_config_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 8 (IP host config pointer) -> IP host config data (134).
 * Mirrors omci_tools' DissectRtpProfileData. */
guint
omci_me_rtpprofiledata_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    if (raw_attrs[7] == OMCI_RAW_UNSET || omci_pointer_is_null(raw_attrs[7]))
        return 0;

    out[0].target_me_class = 134;
    out[0].target_instance = (guint16) raw_attrs[7];
    out[0].explicit_pointer = TRUE;
    out[0].direction = OMCI_PTR_DIR_NONE;
    out[0].source_attr = 8;
    return 1;
}
