/* omci-me-onu2g.c
 * Per-attribute dissection for the ONU2-G Managed Entity (class 257).
 */

#include "omci-me.h"

void omci_me_onu2g_register(int proto_omci);
const omci_attribute_t *omci_me_onu2g_attributes(void);

static int hf_onu2g_equipment_id = -1;
static int hf_onu2g_omcc_version = -1;
static int hf_onu2g_vendor_product_code = -1;
static int hf_onu2g_security_capability = -1;
static int hf_onu2g_security_mode = -1;
static int hf_onu2g_total_priority_queue_number = -1;
static int hf_onu2g_total_traffic_scheduler_number = -1;
static int hf_onu2g_deprecated = -1;
static int hf_onu2g_total_gem_port_id_number = -1;
static int hf_onu2g_sysup_time = -1;
static int hf_onu2g_connectivity_capability = -1;
static int hf_onu2g_current_connectivity_mode = -1;
static int hf_onu2g_qos_configuration_flexibility = -1;
static int hf_onu2g_priority_queue_scale_factor = -1;

static const value_string onu2g_omcc_version[] = {
    { 128, "ITU-T G.984.4 (06/04)" },
    { 129, "ITU-T G.984.4 2004 Amd.1 (06/05)" },
    { 130, "ITU-T G.984.4 2004 Amd.2 (03/06)" },
    { 131, "ITU-T G.984.4 2004 Amd.3 (12/06)" },
    { 132, "ITU-T G.984.4 2008 (02/08)" },
    { 133, "ITU-T G.984.4 2008 Amd.1 (06/09)" },
    { 134, "ITU-T G.984.4 2008 Amd.2 (2009), baseline message set only" },
    { 150, "ITU-T G.984.4 2008 Amd.2 (2009), baseline plus extended message set" },
    { 160, "ITU-T G.988 (2010), baseline message set only" },
    { 161, "ITU-T G.988 Amd.1 (2011), baseline message set only" },
    { 162, "ITU-T G.988 Amd.2 (2012), baseline message set only" },
    { 163, "ITU-T G.988 (2012), baseline message set only" },
    { 164, "ITU-T G.988 Amd.1 (2014), baseline message set only" },
    { 176, "ITU-T G.988 (2010), baseline and extended message set" },
    { 177, "ITU-T G.988 Amd.1 (2011), baseline and extended message set" },
    { 178, "ITU-T G.988 Amd.2 (2012), baseline and extended message set" },
    { 179, "ITU-T G.988 (2012), baseline and extended message set" },
    { 180, "ITU-T G.988 (2012), baseline and extended message set" },
    { 181, "Do not use" },
    { 0, NULL }
};

static const value_string onu2g_security_capability[] = {
    { 0,  "Reserved" },
    { 1,  "AES-128 payload encryption supported" },
    { 2,  "Reserved" },
    { 3,  "AES-128 and AES-256 payload encryption supported" },
    { 7,  "AES-128, AES-256, and Camellia-128 payload encryption supported" },
    { 11, "AES-128, AES-256, and Camellia-256 payload encryption supported" },
    { 15, "AES-128, AES-256, Camellia-128, and Camellia-256 payload encryption supported" },
    { 19, "AES-128, AES-256, and SM4(-128) payload encryption supported" },
    { 23, "AES-128, AES-256, SM4(-128), and Camellia-128 payload encryption supported" },
    { 27, "AES-128, AES-256, SM4(-128), and Camellia-256 payload encryption supported" },
    { 31, "AES-128, AES-256, SM4(-128), Camellia-128, and Camellia-256 payload encryption supported" },
    { 0, NULL }
};

static const value_string onu2g_security_mode[] = {
    { 0, "Reserved" },
    { 1, "AES-128 algorithm" },
    { 2, "AES-256 algorithm" },
    { 3, "Camellia-128 algorithm" },
    { 4, "Camellia-256 algorithm" },
    { 5, "SM4(-128) algorithm" },
    { 0, NULL }
};

static const value_string onu2g_current_connectivity_mode[] = {
    { 0, "No selection (default)" },
    { 1, "N:1 bridging" },
    { 2, "1:M mapping" },
    { 3, "1:P filtering" },
    { 4, "N:M bridge-mapping" },
    { 5, "1:MP map-filtering" },
    { 6, "N:P bridge-filtering" },
    { 7, "N:MP bridge-map-filtering" },
    { 0, NULL }
};

/* Attribute 11 (Connectivity capability): bitmask, bits 1-7. */
static proto_item *
fmt_onu2g_connectivity_capability(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                   guint32 offset, guint16 length, int hf_attr)
{
    static const char *names[8] = {
        NULL, "N:1 bridging", "1:M mapping", "1:P filtering", "N:M bridge-mapping",
        "1:MP map-filtering", "N:P bridge-filtering", "N:MP bridge-map-filtering"
    };
    proto_item *item;
    guint32 raw = tvb_get_ntohs(tvb, offset);
    char buf[512];
    int pos = 0;
    int bit;

    item = proto_tree_add_uint(tree, hf_attr, tvb, offset, length, raw);

    for (bit = 1; bit <= 7; bit++) {
        if (raw & (1 << (bit - 1))) {
            pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%s%s", (pos == 0) ? "" : ", ", names[bit]);
        }
    }
    if (pos == 0) {
        g_snprintf(buf, sizeof(buf), "No capabilities supported");
    }
    proto_item_append_text(item, " (%s)", buf);
    return item;
}

/* Attribute 13 (QoS configuration flexibility): bitmask, bits 1-6. */
static proto_item *
fmt_onu2g_qos_configuration_flexibility(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                         guint32 offset, guint16 length, int hf_attr)
{
    static const char *names[7] = {
        NULL,
        "Priority queue ME: Port field of related port attribute is RW and can point to any T-CONT or UNI port in the same slot",
        "Priority queue ME: traffic scheduler pointer may refer to any other traffic scheduler in the same slot",
        "Traffic scheduler ME: T-CONT pointer is RW",
        "Traffic scheduler ME: Policy attribute is RW",
        "T-CONT ME: Policy attribute is RW",
        "Priority queue ME: Priority field of related port attribute is RW"
    };
    proto_item *item;
    guint32 raw = tvb_get_ntohs(tvb, offset);
    char buf[1024];
    int pos = 0;
    int bit;

    item = proto_tree_add_uint(tree, hf_attr, tvb, offset, length, raw);

    for (bit = 1; bit <= 6; bit++) {
        if (raw & (1 << (bit - 1))) {
            pos += g_snprintf(buf + pos, sizeof(buf) - pos, "%s%s", (pos == 0) ? "" : "; ", names[bit]);
        }
    }
    if (pos == 0) {
        g_snprintf(buf, sizeof(buf), "No QoS flexibility");
    }
    proto_item_append_text(item, " (%s)", buf);
    return item;
}

static const omci_attribute_t onu2g_attrs[16] = {
    { &hf_onu2g_equipment_id,                   20, NULL },
    { &hf_onu2g_omcc_version,                    1, NULL },
    { &hf_onu2g_vendor_product_code,              2, NULL },
    { &hf_onu2g_security_capability,              1, NULL },
    { &hf_onu2g_security_mode,                    1, NULL },
    { &hf_onu2g_total_priority_queue_number,      2, NULL },
    { &hf_onu2g_total_traffic_scheduler_number,   1, NULL },
    { &hf_onu2g_deprecated,                       1, NULL },
    { &hf_onu2g_total_gem_port_id_number,         2, NULL },
    { &hf_onu2g_sysup_time,                       4, NULL },
    { &hf_onu2g_connectivity_capability,          2, fmt_onu2g_connectivity_capability },
    { &hf_onu2g_current_connectivity_mode,        1, NULL },
    { &hf_onu2g_qos_configuration_flexibility,    2, fmt_onu2g_qos_configuration_flexibility },
    { &hf_onu2g_priority_queue_scale_factor,      2, NULL },
};

const omci_attribute_t *
omci_me_onu2g_attributes(void)
{
    return onu2g_attrs;
}

void
omci_me_onu2g_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_onu2g_equipment_id,
          { "Equipment ID", "omci.onu2g.equipment_id", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_omcc_version,
          { "OMCC version", "omci.onu2g.omcc_version", FT_UINT8, BASE_DEC,
            VALS(onu2g_omcc_version), 0x0, NULL, HFILL } },
        { &hf_onu2g_vendor_product_code,
          { "Vendor product code", "omci.onu2g.vendor_product_code", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_security_capability,
          { "Security capability", "omci.onu2g.security_capability", FT_UINT8, BASE_DEC,
            VALS(onu2g_security_capability), 0x0, NULL, HFILL } },
        { &hf_onu2g_security_mode,
          { "Security mode", "omci.onu2g.security_mode", FT_UINT8, BASE_DEC,
            VALS(onu2g_security_mode), 0x0, NULL, HFILL } },
        { &hf_onu2g_total_priority_queue_number,
          { "Total priority queue number", "omci.onu2g.total_priority_queue_number", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_total_traffic_scheduler_number,
          { "Total traffic scheduler number", "omci.onu2g.total_traffic_scheduler_number", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_deprecated,
          { "Deprecated", "omci.onu2g.deprecated", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_total_gem_port_id_number,
          { "Total GEM port-ID number", "omci.onu2g.total_gem_port_id_number", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_sysup_time,
          { "SysUp time", "omci.onu2g.sysup_time", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_connectivity_capability,
          { "Connectivity capability", "omci.onu2g.connectivity_capability", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_current_connectivity_mode,
          { "Current connectivity mode", "omci.onu2g.current_connectivity_mode", FT_UINT8, BASE_DEC,
            VALS(onu2g_current_connectivity_mode), 0x0, NULL, HFILL } },
        { &hf_onu2g_qos_configuration_flexibility,
          { "QoS configuration flexibility", "omci.onu2g.qos_configuration_flexibility", FT_UINT16, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_onu2g_priority_queue_scale_factor,
          { "Priority queue scale factor", "omci.onu2g.priority_queue_scale_factor", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
