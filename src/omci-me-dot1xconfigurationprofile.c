/* omci-me-dot1xconfigurationprofile.c
 * Per-attribute dissection for the Dot1X Configuration Profile
 * Managed Entity (class 291).
 */

#include "omci-me.h"
#include <epan/to_str.h>

void omci_me_dot1xconfigurationprofile_register(int proto_omci);
guint omci_me_dot1xconfigurationprofile_resolve_pointer(const guint32 raw_attrs[16],
                                                         omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_dot1xconfigurationprofile_attributes(void);

static int hf_dot1xconfigurationprofile_circuit_id_prefix = -1;
static int hf_dot1xconfigurationprofile_fallback_policy = -1;
static int hf_dot1xconfigurationprofile_auth_server_1 = -1;
static int hf_dot1xconfigurationprofile_shared_secret_auth1 = -1;
static int hf_dot1xconfigurationprofile_auth_server_2 = -1;
static int hf_dot1xconfigurationprofile_shared_secret_auth2 = -1;
static int hf_dot1xconfigurationprofile_auth_server_3 = -1;
static int hf_dot1xconfigurationprofile_shared_secret_auth3 = -1;
static int hf_dot1xconfigurationprofile_olt_proxy_address = -1;
static int hf_dot1xconfigurationprofile_calling_station_id_format = -1;

static const value_string dot1xconfigurationprofile_fallback_policy[] = {
    { 0, "Causes IEEE 802.1X conversations to succeed when no external authentication server is accessible" },
    { 1, "Causes IEEE 802.1X conversations to fail when no external authentication server is accessible" },
    { 0, NULL }
};

static const value_string dot1xconfigurationprofile_calling_station_id_format[] = {
    { 0,    "ONU's internal default" },
    { 1,    "Hyphen (-) delimiter" },
    { 2,    "Colon (:) delimiter" },
    { 3,    "No delimiter" },
    { 0x20, "0x20 - Use this value as the delimiter" },
    { 0x7E, "0x7E - Use this value as the delimiter" },
    { 0xF0, "0xF0 Vendor-specific use" },
    { 0xFE, "0xFE Vendor-specific use" },
    { 0, NULL }
};

/* Attribute 9 (OLT proxy address): 0.0.0.0 = no proxy required. */
static proto_item *
fmt_dot1xconfigurationprofile_olt_proxy_address(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                                 guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ipv4(tvb, offset);
    if (raw == 0) {
        return proto_tree_add_ipv4_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "no proxy is required");
    }
    return proto_tree_add_ipv4_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "Proxy Address is: %s", tvb_ip_to_str(pinfo->pool, tvb, offset));
}

static const omci_attribute_t dot1xconfigurationprofile_attrs[16] = {
    { &hf_dot1xconfigurationprofile_circuit_id_prefix,          2, NULL },
    { &hf_dot1xconfigurationprofile_fallback_policy,            1, NULL },
    { &hf_dot1xconfigurationprofile_auth_server_1,              2, NULL },
    { &hf_dot1xconfigurationprofile_shared_secret_auth1,       25, NULL },
    { &hf_dot1xconfigurationprofile_auth_server_2,              2, NULL },
    { &hf_dot1xconfigurationprofile_shared_secret_auth2,       25, NULL },
    { &hf_dot1xconfigurationprofile_auth_server_3,              2, NULL },
    { &hf_dot1xconfigurationprofile_shared_secret_auth3,       25, NULL },
    { &hf_dot1xconfigurationprofile_olt_proxy_address,          4, fmt_dot1xconfigurationprofile_olt_proxy_address },
    { &hf_dot1xconfigurationprofile_calling_station_id_format,  2, NULL },
};

const omci_attribute_t *
omci_me_dot1xconfigurationprofile_attributes(void)
{
    return dot1xconfigurationprofile_attrs;
}

void
omci_me_dot1xconfigurationprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_dot1xconfigurationprofile_circuit_id_prefix,
          { "Circuit ID prefix", "omci.dot1xconfigurationprofile.circuit_id_prefix", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_fallback_policy,
          { "Fallback policy", "omci.dot1xconfigurationprofile.fallback_policy", FT_UINT8, BASE_DEC,
            VALS(dot1xconfigurationprofile_fallback_policy), 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_auth_server_1,
          { "Auth server 1", "omci.dot1xconfigurationprofile.auth_server_1", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_shared_secret_auth1,
          { "Shared secret auth1", "omci.dot1xconfigurationprofile.shared_secret_auth1", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_auth_server_2,
          { "Auth server 2", "omci.dot1xconfigurationprofile.auth_server_2", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_shared_secret_auth2,
          { "Shared secret auth2", "omci.dot1xconfigurationprofile.shared_secret_auth2", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_auth_server_3,
          { "Auth server 3", "omci.dot1xconfigurationprofile.auth_server_3", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_shared_secret_auth3,
          { "Shared secret auth3", "omci.dot1xconfigurationprofile.shared_secret_auth3", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_olt_proxy_address,
          { "OLT proxy address", "omci.dot1xconfigurationprofile.olt_proxy_address", FT_IPv4, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xconfigurationprofile_calling_station_id_format,
          { "Calling station ID format", "omci.dot1xconfigurationprofile.calling_station_id_format",
            FT_UINT16, BASE_DEC, VALS(dot1xconfigurationprofile_calling_station_id_format), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attributes 1, 3, 5, 7 (authentication/CID string pointers) -> Large
 * string (157), each independently. Mirrors omci_tools'
 * DissectDot1xConfigProfile. */
guint
omci_me_dot1xconfigurationprofile_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;
    static const guint string_attrs[] = { 1, 3, 5, 7 };
    guint i;

    for (i = 0; i < G_N_ELEMENTS(string_attrs); i++) {
        guint idx = string_attrs[i] - 1;
        if (raw_attrs[idx] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[idx])) {
            out[n].target_me_class = 157;
            out[n].target_instance = (guint16) raw_attrs[idx];
            out[n].explicit_pointer = TRUE;
            out[n].direction = OMCI_PTR_DIR_NONE;
            out[n].source_attr = (guint8) string_attrs[i];
            n++;
        }
    }
    return n;
}
