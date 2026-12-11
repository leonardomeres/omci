/* omci-me-dot1agmep.c
 * Per-attribute dissection for the Dot1ag MEP
 * Managed Entity (class 302).
 */

#include "omci-me.h"

void omci_me_dot1agmep_register(int proto_omci);
guint omci_me_dot1agmep_resolve_pointer(const guint32 raw_attrs[16],
                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_dot1agmep_attributes(void);

static int hf_dot1agmep_layer_2_entity_pointer = -1;
static int hf_dot1agmep_layer_2_type = -1;
static int hf_dot1agmep_ma_pointer = -1;
static int hf_dot1agmep_mep_id = -1;
static int hf_dot1agmep_mep_control = -1;
static int hf_dot1agmep_primary_vlan = -1;
static int hf_dot1agmep_administrative_state = -1;
static int hf_dot1agmep_ccm_and_ltm_priority = -1;
static int hf_dot1agmep_egress_identifier = -1;
static int hf_dot1agmep_peer_mep_ids = -1;
static int hf_dot1agmep_eth_ais_control = -1;
static int hf_dot1agmep_fault_alarm_threshold = -1;
static int hf_dot1agmep_alarm_declaration_soak_time = -1;
static int hf_dot1agmep_alarm_clear_soak_time = -1;

static const value_string dot1agmep_layer_2_type[] = {
    { 0, "MAC bridge port" },
    { 1, "IEEE 802.1p mapper" },
    { 0, NULL }
};

static const value_string dot1agmep_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 0, NULL }
};

static const value_string dot1agmep_fault_alarm_threshold[] = {
    { 1, "All defects generate alarms" },
    { 2, "Alarm from MACstatus, RemoteCCM, ErrorCCM, XconCCM" },
    { 3, "Alarm from RemoteCCM, ErrorCCM, XconCCM" },
    { 4, "Alarm from ErrorCCM, XconCCM" },
    { 5, "Alarm from XconCCM" },
    { 6, "No alarms reported" },
    { 0, NULL }
};

/* Attribute 5 (MEP control): bitmask. */
static proto_item *
fmt_dot1agmep_mep_control(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                           guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    char buf[256];
    size_t len = 0;
    buf[0] = '\0';

    if (raw & 0x02) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sMEP generates CCMs", len ? ", " : "");
    if (raw & 0x04) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable ITU-T Y.1731 server MEP function", len ? ", " : "");
    if (raw & 0x08) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sEnable generation of Ethernet AIS", len ? ", " : "");
    if (raw & 0x10) len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%sUp MEP (facing bridge core)", len ? ", " : "");

    if (len == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "None");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%s", buf);
}

/* Attribute 8 (CCM and LTM priority): 0xFF = default IEEE 802.1ag priority. */
static proto_item *
fmt_dot1agmep_ccm_and_ltm_priority(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                    guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_guint8(tvb, offset);
    if (raw == 0xFF) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                 "Default IEEE 802.1ag priority");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "Priority %u", raw);
}

/* Attribute 10 (Peer MEP IDs): up to 12 2-byte MEP IDs, 0 = unused slot. */
static proto_item *
fmt_dot1agmep_peer_mep_ids(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                            guint32 offset, guint16 length, int hf_attr)
{
    char buf[256];
    size_t len = 0;
    guint16 i;
    buf[0] = '\0';

    for (i = 0; i + 1 < length; i += 2) {
        guint16 id = tvb_get_ntohs(tvb, offset + i);
        if (id == 0)
            continue;
        len += (size_t)g_snprintf(buf + len, sizeof(buf) - len, "%s%u", len ? ", " : "", id);
    }

    if (len == 0) {
        return proto_tree_add_bytes_format_value(tree, hf_attr, tvb, offset, length, NULL, "None");
    }
    return proto_tree_add_bytes_format_value(tree, hf_attr, tvb, offset, length, NULL, "%s", buf);
}

/* Attribute 11 (ETH AIS control): CCM period bit + priority + level nibble. */
static proto_item *
fmt_dot1agmep_eth_ais_control(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                               guint32 offset, guint16 length, int hf_attr)
{
    guint8 raw = tvb_get_guint8(tvb, offset);
    const char *period = (raw & 0x01) ? "Once per minute" : "Once per second";
    guint8 priority = (raw >> 1) & 0x07;
    guint8 level = (raw >> 4) & 0x07;

    return proto_tree_add_uint_format_value(
        tree, hf_attr, tvb, offset, length, raw,
        "Period: %s, Priority: %u, Level: %u", period, priority, level);
}

/* Attributes 13/14 (Alarm declaration/clear soak time): 10 ms units. */
static proto_item *
fmt_dot1agmep_soak_time(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                         guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u (10ms units)", raw);
}

static const omci_attribute_t dot1agmep_attrs[16] = {
    { &hf_dot1agmep_layer_2_entity_pointer,      2, NULL, TRUE },
    { &hf_dot1agmep_layer_2_type,                1, NULL, TRUE },
    { &hf_dot1agmep_ma_pointer,                  2, NULL, TRUE },
    { &hf_dot1agmep_mep_id,                      2, NULL, TRUE },
    { &hf_dot1agmep_mep_control,                 1, fmt_dot1agmep_mep_control, TRUE },
    { &hf_dot1agmep_primary_vlan,                2, NULL, TRUE },
    { &hf_dot1agmep_administrative_state,        1, NULL, TRUE },
    { &hf_dot1agmep_ccm_and_ltm_priority,        1, fmt_dot1agmep_ccm_and_ltm_priority, TRUE },
    { &hf_dot1agmep_egress_identifier,           8, NULL, TRUE },
    { &hf_dot1agmep_peer_mep_ids,                24, fmt_dot1agmep_peer_mep_ids },
    { &hf_dot1agmep_eth_ais_control,             1, fmt_dot1agmep_eth_ais_control, TRUE },
    { &hf_dot1agmep_fault_alarm_threshold,       1, NULL, TRUE },
    { &hf_dot1agmep_alarm_declaration_soak_time, 2, fmt_dot1agmep_soak_time },
    { &hf_dot1agmep_alarm_clear_soak_time,       2, fmt_dot1agmep_soak_time },
};

const omci_attribute_t *
omci_me_dot1agmep_attributes(void)
{
    return dot1agmep_attrs;
}

void
omci_me_dot1agmep_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_dot1agmep_layer_2_entity_pointer,
          { "Layer 2 entity pointer", "omci.dot1agmep.layer_2_entity_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_layer_2_type,
          { "Layer 2 type", "omci.dot1agmep.layer_2_type", FT_UINT8, BASE_DEC,
            VALS(dot1agmep_layer_2_type), 0x0, NULL, HFILL } },
        { &hf_dot1agmep_ma_pointer,
          { "MA pointer", "omci.dot1agmep.ma_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_mep_id,
          { "MEP ID", "omci.dot1agmep.mep_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_mep_control,
          { "MEP control", "omci.dot1agmep.mep_control", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_primary_vlan,
          { "Primary VLAN", "omci.dot1agmep.primary_vlan", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_administrative_state,
          { "Administrative state", "omci.dot1agmep.administrative_state", FT_UINT8, BASE_DEC,
            VALS(dot1agmep_administrative_state), 0x0, NULL, HFILL } },
        { &hf_dot1agmep_ccm_and_ltm_priority,
          { "CCM and LTM priority", "omci.dot1agmep.ccm_and_ltm_priority", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_egress_identifier,
          { "Egress identifier", "omci.dot1agmep.egress_identifier", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_peer_mep_ids,
          { "Peer MEP IDs", "omci.dot1agmep.peer_mep_ids", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_eth_ais_control,
          { "ETH AIS control", "omci.dot1agmep.eth_ais_control", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_fault_alarm_threshold,
          { "Fault alarm threshold", "omci.dot1agmep.fault_alarm_threshold", FT_UINT8, BASE_DEC,
            VALS(dot1agmep_fault_alarm_threshold), 0x0, NULL, HFILL } },
        { &hf_dot1agmep_alarm_declaration_soak_time,
          { "Alarm declaration soak time", "omci.dot1agmep.alarm_declaration_soak_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1agmep_alarm_clear_soak_time,
          { "Alarm clear soak time", "omci.dot1agmep.alarm_clear_soak_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (Layer 2 entity pointer) is a pointer whose target class
 * only attribute 2's own value (the layer 2 entity type selector) can
 * tell apart - 1 means 802.1p mapper service profile (130), anything else
 * means MAC bridge port configuration data (47), matching omci_tools'
 * DissectDot1agMep. Attribute 3 (MA pointer) -> Dot1ag maintenance
 * association (300, not independently dissected by this plugin - shows
 * as a phantom node in complete mode). */
guint
omci_me_dot1agmep_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[0])) {
        out[n].target_me_class = (raw_attrs[1] == 1) ? 130 : 47;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }
    if (raw_attrs[2] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[2])) {
        out[n].target_me_class = 300;
        out[n].target_instance = (guint16) raw_attrs[2];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 3;
        n++;
    }
    return n;
}
