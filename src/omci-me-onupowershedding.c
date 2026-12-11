/* omci-me-onupowershedding.c
 * Per-attribute dissection for the ONU Power Shedding Managed Entity
 * (class 133).
 */

#include "omci-me.h"

void omci_me_onupowershedding_register(int proto_omci);
const omci_attribute_t *omci_me_onupowershedding_attributes(void);

static int hf_onupowershedding_restore_power_timer_reset_interval = -1;
static int hf_onupowershedding_data_class_shedding_interval = -1;
static int hf_onupowershedding_voice_class_shedding_interval = -1;
static int hf_onupowershedding_video_overlay_class_shedding_interval = -1;
static int hf_onupowershedding_video_return_class_shedding_interval = -1;
static int hf_onupowershedding_dsl_class_shedding_interval = -1;
static int hf_onupowershedding_atm_class_shedding_interval = -1;
static int hf_onupowershedding_ces_class_shedding_interval = -1;
static int hf_onupowershedding_frame_class_shedding_interval = -1;
static int hf_onupowershedding_sonet_class_shedding_interval = -1;
static int hf_onupowershedding_shedding_status = -1;

/* Attribute 1 (Restore power timer reset interval): plain seconds. */
static proto_item *
fmt_onupowershedding_seconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                              guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u seconds", raw);
}

/* Attributes 2-10 (per-class shedding intervals): 0 = disabled, 1 =
 * immediate, otherwise a seconds value. */
static proto_item *
fmt_onupowershedding_shedding_interval(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                        guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Power Shedding Disabled (0)");
    }
    if (raw == 1) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "Immediate Power Shedding Enabled (1)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u seconds", raw);
}

/* Attribute 11 (Shedding status): 16-bit bitmask, bit 15 = Data class down
 * to bit 7 = SDH/SONET class, bits 6-0 reserved; set bit = "Shed". */
static proto_item *
fmt_onupowershedding_shedding_status(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                      guint32 offset, guint16 length, int hf_attr)
{
    static const char *class_names[16] = {
        "Data class", "Voice class", "Video overlay class", "Video return class",
        "DSL class", "ATM class", "CES class", "Frame class",
        "Sdh-sonet class", "Reserved (bit 6)", "Reserved (bit 5)", "Reserved (bit 4)",
        "Reserved (bit 3)", "Reserved (bit 2)", "Reserved (bit 1)", "Reserved (bit 0)"
    };
    proto_item *item;
    guint16 raw = tvb_get_ntohs(tvb, offset);
    char buf[16 * 32];
    int pos = 0;
    int i;

    item = proto_tree_add_uint(tree, hf_attr, tvb, offset, length, raw);

    for (i = 15; i >= 0; i--) {
        int active = (raw >> i) & 1;
        pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%s%s: %s",
                           (i == 15) ? "" : "; ", class_names[15 - i],
                           active ? "Shed" : "Restored");
    }
    proto_item_append_text(item, " (%s)", buf);
    return item;
}

static const omci_attribute_t onupowershedding_attrs[16] = {
    { &hf_onupowershedding_restore_power_timer_reset_interval, 2, fmt_onupowershedding_seconds },
    { &hf_onupowershedding_data_class_shedding_interval,        2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_voice_class_shedding_interval,       2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_video_overlay_class_shedding_interval, 2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_video_return_class_shedding_interval,  2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_dsl_class_shedding_interval,         2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_atm_class_shedding_interval,         2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_ces_class_shedding_interval,         2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_frame_class_shedding_interval,       2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_sonet_class_shedding_interval,       2, fmt_onupowershedding_shedding_interval },
    { &hf_onupowershedding_shedding_status,                     2, fmt_onupowershedding_shedding_status },
};

const omci_attribute_t *
omci_me_onupowershedding_attributes(void)
{
    return onupowershedding_attrs;
}

void
omci_me_onupowershedding_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_onupowershedding_restore_power_timer_reset_interval,
          { "Restore power timer reset interval", "omci.onupowershedding.restore_power_timer_reset_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_data_class_shedding_interval,
          { "Data class shedding interval", "omci.onupowershedding.data_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_voice_class_shedding_interval,
          { "Voice class shedding interval", "omci.onupowershedding.voice_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_video_overlay_class_shedding_interval,
          { "Video overlay class shedding interval", "omci.onupowershedding.video_overlay_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_video_return_class_shedding_interval,
          { "Video return class shedding interval", "omci.onupowershedding.video_return_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_dsl_class_shedding_interval,
          { "DSL class shedding interval", "omci.onupowershedding.dsl_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_atm_class_shedding_interval,
          { "ATM class shedding interval", "omci.onupowershedding.atm_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_ces_class_shedding_interval,
          { "CES class shedding interval", "omci.onupowershedding.ces_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_frame_class_shedding_interval,
          { "Frame class shedding interval", "omci.onupowershedding.frame_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_sonet_class_shedding_interval,
          { "SONET class shedding interval", "omci.onupowershedding.sonet_class_shedding_interval", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onupowershedding_shedding_status,
          { "Shedding status", "omci.onupowershedding.shedding_status", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
