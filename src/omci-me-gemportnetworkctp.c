/* omci-me-gemportnetworkctp.c
 * Per-attribute dissection for the GEM Port Network CTP Managed Entity
 * (class 268).
 */

#include "omci-me.h"

void omci_me_gemportnetworkctp_register(int proto_omci);
const omci_attribute_t *omci_me_gemportnetworkctp_attributes(void);
guint omci_me_gemportnetworkctp_resolve_pointer(const guint32 raw_attrs[16],
                                                 omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

/* Used by omci-svg.c's add_special_content to show the same decoded
 * Direction text the Wireshark tree shows via hf_gemportnetworkctp_direction's
 * value_string, without exposing that static table itself. "?" for an
 * unset or out-of-range raw value. */
const char *omci_me_gemportnetworkctp_direction_str(guint32 raw);

static int hf_gemportnetworkctp_port_id_value = -1;
static int hf_gemportnetworkctp_tcont_pointer = -1;
static int hf_gemportnetworkctp_direction = -1;
static int hf_gemportnetworkctp_traffic_management_pointer_upstream = -1;
static int hf_gemportnetworkctp_traffic_descriptor_profile_pointer = -1;
static int hf_gemportnetworkctp_uni_counter = -1;
static int hf_gemportnetworkctp_priority_queue_pointer_downstream = -1;
static int hf_gemportnetworkctp_encryption_state = -1;
static int hf_gemportnetworkctp_traffic_descriptor_profile_pointer_downstream = -1;
static int hf_gemportnetworkctp_encryption_key_ring = -1;

static const value_string gemportnetworkctp_direction[] = {
    { 1, "UNI-to-ANI (1)" },
    { 2, "ANI-to-UNI (2)" },
    { 3, "Bidirectional (3)" },
    { 0, NULL }
};

static const value_string gemportnetworkctp_encryption_key_ring[] = {
    { 0, "No encryption (0)" },
    { 1, "Unicast payload encryption in both directions (1)" },
    { 2, "Broadcast (multicast) encryption (2)" },
    { 3, "Unicast encryption, downstream only (3)" },
    { 0, NULL }
};

static const value_string gemportnetworkctp_encryption_state[] = {
    { 0,  "Not encrypted" },
    { 1,  "AES-128 payload encryption supported" },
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

const char *
omci_me_gemportnetworkctp_direction_str(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return "?";
    return val_to_str_const((guint8) raw, gemportnetworkctp_direction, "?");
}

/* Attribute 7 (Priority queue pointer for downstream): 0xFFFF is a valid
 * "no pointer" sentinel and is shown plain, like every other value. */
static const omci_attribute_t gemportnetworkctp_attrs[16] = {
    { &hf_gemportnetworkctp_port_id_value,                              2, NULL, TRUE },
    { &hf_gemportnetworkctp_tcont_pointer,                              2, NULL, TRUE },
    { &hf_gemportnetworkctp_direction,                                  1, NULL, TRUE },
    { &hf_gemportnetworkctp_traffic_management_pointer_upstream,        2, NULL, TRUE },
    { &hf_gemportnetworkctp_traffic_descriptor_profile_pointer,         2, NULL, TRUE },
    { &hf_gemportnetworkctp_uni_counter,                                1, NULL },
    { &hf_gemportnetworkctp_priority_queue_pointer_downstream,          2, NULL, TRUE },
    { &hf_gemportnetworkctp_encryption_state,                           1, NULL },
    { &hf_gemportnetworkctp_traffic_descriptor_profile_pointer_downstream, 2, NULL, TRUE },
    { &hf_gemportnetworkctp_encryption_key_ring,                        1, NULL, TRUE },
};

const omci_attribute_t *
omci_me_gemportnetworkctp_attributes(void)
{
    return gemportnetworkctp_attrs;
}

void
omci_me_gemportnetworkctp_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_gemportnetworkctp_port_id_value,
          { "Port id value", "omci.gemportnetworkctp.port_id_value", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_tcont_pointer,
          { "TCONT pointer", "omci.gemportnetworkctp.tcont_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_direction,
          { "Direction", "omci.gemportnetworkctp.direction", FT_UINT8, BASE_DEC,
            VALS(gemportnetworkctp_direction), 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_traffic_management_pointer_upstream,
          { "Traffic management pointer for upstream", "omci.gemportnetworkctp.traffic_management_pointer_upstream", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_traffic_descriptor_profile_pointer,
          { "Traffic descriptor profile pointer", "omci.gemportnetworkctp.traffic_descriptor_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_uni_counter,
          { "UNI counter", "omci.gemportnetworkctp.uni_counter", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_priority_queue_pointer_downstream,
          { "Priority queue pointer for downstream", "omci.gemportnetworkctp.priority_queue_pointer_downstream", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_encryption_state,
          { "Encryption state", "omci.gemportnetworkctp.encryption_state", FT_UINT8, BASE_DEC,
            VALS(gemportnetworkctp_encryption_state), 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_traffic_descriptor_profile_pointer_downstream,
          { "Traffic descriptor profile pointer for downstream", "omci.gemportnetworkctp.traffic_descriptor_profile_pointer_downstream", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_gemportnetworkctp_encryption_key_ring,
          { "Encryption key ring", "omci.gemportnetworkctp.encryption_key_ring", FT_UINT8, BASE_DEC,
            VALS(gemportnetworkctp_encryption_key_ring), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (TCONT pointer) -> T-CONT (262); attribute 4 (Traffic
 * management pointer upstream), when nonzero -> Priority Queue-G (277);
 * attribute 5 (Traffic descriptor profile pointer) -> Traffic Descriptor
 * (280); attribute 7 (Priority queue pointer downstream), unless the null
 * sentinel 0xFFFF -> Priority Queue-G (277); attribute 9 (Traffic
 * descriptor profile pointer downstream) -> Traffic Descriptor (280).
 * Mirrors omci_tools/internal/omci/me.go's DissectGemPortNetworkCtp. */
guint
omci_me_gemportnetworkctp_resolve_pointer(const guint32 raw_attrs[16],
                                           omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[1] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 262;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    if (raw_attrs[3] != OMCI_RAW_UNSET && raw_attrs[3] != 0 && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 277;
        out[n].target_instance = (guint16) raw_attrs[3];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 4;
        n++;
    }
    if (raw_attrs[4] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 280;
        out[n].target_instance = (guint16) raw_attrs[4];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 5;
        n++;
    }
    if (raw_attrs[6] != OMCI_RAW_UNSET && raw_attrs[6] != 0xFFFF && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 277;
        out[n].target_instance = (guint16) raw_attrs[6];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 7;
        n++;
    }
    if (raw_attrs[8] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 280;
        out[n].target_instance = (guint16) raw_attrs[8];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 9;
        n++;
    }

    return n;
}
