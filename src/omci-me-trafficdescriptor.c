/* omci-me-trafficdescriptor.c
 * Per-attribute dissection for the Traffic Descriptor Managed Entity
 * (class 280).
 */

#include "omci-me.h"

void omci_me_trafficdescriptor_register(int proto_omci);
const omci_attribute_t *omci_me_trafficdescriptor_attributes(void);

static int hf_trafficdescriptor_cir = -1;
static int hf_trafficdescriptor_pir = -1;
static int hf_trafficdescriptor_cbs = -1;
static int hf_trafficdescriptor_pbs = -1;
static int hf_trafficdescriptor_colour_mode = -1;
static int hf_trafficdescriptor_ingress_colour_marking = -1;
static int hf_trafficdescriptor_egress_colour_marking = -1;
static int hf_trafficdescriptor_meter_type = -1;

static const value_string trafficdescriptor_colour_mode[] = {
    { 0, "Colour-blind" },
    { 1, "Colour-aware" },
    { 0, NULL }
};

static const value_string trafficdescriptor_colour_marking[] = {
    { 0, "No marking" },
    { 1, "Internal marking only" },
    { 2, "DEI [IEEE 802.1ad]" },
    { 3, "PCP 8P0D [IEEE 802.1ad]" },
    { 4, "PCP 7P1D [IEEE 802.1ad]" },
    { 5, "PCP 6P2D [IEEE 802.1ad]" },
    { 6, "PCP 5P3D [IEEE 802.1ad]" },
    { 7, "DSCP AF class [IETF RFC 2597]" },
    { 0, NULL }
};

static const value_string trafficdescriptor_meter_type[] = {
    { 0, "Not specified" },
    { 1, "[b-IETF RFC 4115]" },
    { 2, "[b-IETF RFC 2698]" },
    { 0, NULL }
};

/* Attributes 1/3 (CIR/CBS): 0 means "Default value". */
static proto_item *
fmt_trafficdescriptor_default_or_bps(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Default value (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes per second", raw);
}

/* Attributes 2/4 (PIR/PBS): 0 means "ONU's factory policy". */
static proto_item *
fmt_trafficdescriptor_factory_or_bps(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohl(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "ONU's factory policy (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes per second", raw);
}

static const omci_attribute_t trafficdescriptor_attrs[16] = {
    { &hf_trafficdescriptor_cir,                     4, fmt_trafficdescriptor_default_or_bps, TRUE },
    { &hf_trafficdescriptor_pir,                     4, fmt_trafficdescriptor_factory_or_bps, TRUE },
    { &hf_trafficdescriptor_cbs,                     4, fmt_trafficdescriptor_default_or_bps, TRUE },
    { &hf_trafficdescriptor_pbs,                     4, fmt_trafficdescriptor_factory_or_bps, TRUE },
    { &hf_trafficdescriptor_colour_mode,             1, NULL, TRUE },
    { &hf_trafficdescriptor_ingress_colour_marking,  1, NULL, TRUE },
    { &hf_trafficdescriptor_egress_colour_marking,   1, NULL, TRUE },
    { &hf_trafficdescriptor_meter_type,              1, NULL, TRUE },
};

const omci_attribute_t *
omci_me_trafficdescriptor_attributes(void)
{
    return trafficdescriptor_attrs;
}

void
omci_me_trafficdescriptor_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_trafficdescriptor_cir,
          { "CIR", "omci.trafficdescriptor.cir", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_pir,
          { "PIR", "omci.trafficdescriptor.pir", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_cbs,
          { "CBS", "omci.trafficdescriptor.cbs", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_pbs,
          { "PBS", "omci.trafficdescriptor.pbs", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_colour_mode,
          { "Colour mode", "omci.trafficdescriptor.colour_mode", FT_UINT8, BASE_DEC,
            VALS(trafficdescriptor_colour_mode), 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_ingress_colour_marking,
          { "Ingress colour marking", "omci.trafficdescriptor.ingress_colour_marking", FT_UINT8, BASE_DEC,
            VALS(trafficdescriptor_colour_marking), 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_egress_colour_marking,
          { "Egress colour marking", "omci.trafficdescriptor.egress_colour_marking", FT_UINT8, BASE_DEC,
            VALS(trafficdescriptor_colour_marking), 0x0, NULL, HFILL } },
        { &hf_trafficdescriptor_meter_type,
          { "Meter type", "omci.trafficdescriptor.meter_type", FT_UINT8, BASE_DEC,
            VALS(trafficdescriptor_meter_type), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
