/* omci-me-multicastgemiwtp.c
 * Per-attribute dissection for the Multicast GEM Interworking Termination
 * Point Managed Entity (class 281).
 */

#include <epan/to_str.h>
#include "omci-me.h"

void omci_me_multicastgemiwtp_register(int proto_omci);
const omci_attribute_t *omci_me_multicastgemiwtp_attributes(void);
guint omci_me_multicastgemiwtp_resolve_pointer(const guint32 raw_attrs[16],
                                                omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

/* Used by omci-svg.c's add_special_content to show the same decoded
 * Interworking option text the Wireshark tree shows via
 * hf_multicastgemiwtp_interworking_option's value_string, without
 * exposing that static table itself. "?" for an unset or out-of-range
 * raw value. */
const char *omci_me_multicastgemiwtp_interworking_option_str(guint32 raw);

static int hf_multicastgemiwtp_gem_port_network_ctp_connectivity_pointer = -1;
static int hf_multicastgemiwtp_interworking_option = -1;
static int hf_multicastgemiwtp_service_profile_pointer = -1;
static int hf_multicastgemiwtp_not_used_1 = -1;
static int hf_multicastgemiwtp_pptp_counter = -1;
static int hf_multicastgemiwtp_operational_state = -1;
static int hf_multicastgemiwtp_gal_profile_pointer = -1;
static int hf_multicastgemiwtp_not_used_2 = -1;
static int hf_multicastgemiwtp_ipv4_multicast_address_table = -1;
static int hf_multicastgemiwtp_ipv6_multicast_address_table = -1;

static const value_string multicastgemiwtp_interworking_option[] = {
    { 0, "no-op or don't care (0)" },
    { 1, "MAC bridged LAN" },
    { 3, "Reserved" },
    { 5, "IEEE 802.1p mapper" },
    { 0, NULL }
};

static const value_string multicastgemiwtp_operational_state[] = {
    { 0, "Enabled" },
    { 1, "Disabled" },
    { 2, "Unknown" },
    { 0, NULL }
};

const char *
omci_me_multicastgemiwtp_interworking_option_str(guint32 raw)
{
    if (raw == OMCI_RAW_UNSET)
        return "?";
    return val_to_str_const((guint8) raw, multicastgemiwtp_interworking_option, "?");
}

/* Attribute 9 (IPv4 multicast address table): 12 bytes, a single entry
 * (GEM Port ID(2), Secondary key(2), IPv4 range start(4), IPv4 range
 * stop(4)), matching Go's dissectIPv4MulticastTable(). */
static proto_item *
fmt_multicastgemiwtp_ipv4_multicast_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                           guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 gem_port_id = tvb_get_ntohs(tvb, offset);
    guint16 secondary_key = tvb_get_ntohs(tvb, offset + 2);

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": GEM Port ID: %u, Secondary Key: %u, "
                                  "IP Multicast DA Range Start: %s, IP Multicast DA Range Stop: %s",
                            gem_port_id, secondary_key,
                            tvb_ip_to_str(pinfo->pool, tvb, offset + 4),
                            tvb_ip_to_str(pinfo->pool, tvb, offset + 8));
    return item;
}

/* Attribute 10 (IPv6 multicast address table): 24 bytes total, laid out by
 * Go as GEM Port ID(2), Secondary key(2), then 20 bytes it slices into a
 * 4-byte "range start (LSB)", a 4-byte "range stop (LSB)" and a remaining
 * 12-byte "IP DA (MSB)" - none of which are valid 4- or 16-byte IP address
 * lengths, so Go's net.IP.String() on the last field actually produces a
 * "?"+hex fallback string, not a real address (also true for the 4-byte
 * "range start/stop" pieces read as a full address when they are really
 * only half of one). The G.988 field boundaries are reproduced here, but
 * shown as plain hex/decimal rather than pretending they decode to IP
 * addresses the way Go's broken formatting implies. */
static proto_item *
fmt_multicastgemiwtp_ipv6_multicast_table(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                           guint32 offset, guint16 length, int hf_attr)
{
    proto_item *item;
    guint16 gem_port_id = tvb_get_ntohs(tvb, offset);
    guint16 secondary_key = tvb_get_ntohs(tvb, offset + 2);
    guint32 range_start_lsb = tvb_get_ntohl(tvb, offset + 4);
    guint32 range_stop_lsb = tvb_get_ntohl(tvb, offset + 8);
    const guint8 *da_msb = tvb_get_ptr(tvb, offset + 12, 12);
    char da_msb_hex[12 * 2 + 1];
    int i;

    for (i = 0; i < 12; i++) {
        g_snprintf(da_msb_hex + i * 2, 3, "%02x", da_msb[i]);
    }

    item = proto_tree_add_item(tree, hf_attr, tvb, offset, length, ENC_NA);
    proto_item_append_text(item, ": GEM Port ID: %u, Secondary Key: %u, "
                                  "Range Start (LSB, 4 bytes): 0x%08x, Range Stop (LSB, 4 bytes): 0x%08x, "
                                  "DA (MSB, 12 bytes): %s",
                            gem_port_id, secondary_key, range_start_lsb, range_stop_lsb, da_msb_hex);
    return item;
}

static const omci_attribute_t multicastgemiwtp_attrs[16] = {
    { &hf_multicastgemiwtp_gem_port_network_ctp_connectivity_pointer, 2, NULL, TRUE },
    { &hf_multicastgemiwtp_interworking_option,                      1, NULL, TRUE },
    { &hf_multicastgemiwtp_service_profile_pointer,                  2, NULL, TRUE },
    { &hf_multicastgemiwtp_not_used_1,                                2, NULL, TRUE },
    { &hf_multicastgemiwtp_pptp_counter,                              1, NULL },
    { &hf_multicastgemiwtp_operational_state,                        1, NULL },
    { &hf_multicastgemiwtp_gal_profile_pointer,                      2, NULL, TRUE },
    { &hf_multicastgemiwtp_not_used_2,                               1, NULL, TRUE },
    { &hf_multicastgemiwtp_ipv4_multicast_address_table,            12, fmt_multicastgemiwtp_ipv4_multicast_table },
    { &hf_multicastgemiwtp_ipv6_multicast_address_table,            24, fmt_multicastgemiwtp_ipv6_multicast_table },
};

const omci_attribute_t *
omci_me_multicastgemiwtp_attributes(void)
{
    return multicastgemiwtp_attrs;
}

void
omci_me_multicastgemiwtp_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_multicastgemiwtp_gem_port_network_ctp_connectivity_pointer,
          { "GEM port network CTP connectivity pointer", "omci.multicastgemiwtp.gem_port_network_ctp_connectivity_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_interworking_option,
          { "Interworking option", "omci.multicastgemiwtp.interworking_option", FT_UINT8, BASE_DEC,
            VALS(multicastgemiwtp_interworking_option), 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_service_profile_pointer,
          { "Service profile pointer", "omci.multicastgemiwtp.service_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_not_used_1,
          { "Not used 1", "omci.multicastgemiwtp.not_used_1", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_pptp_counter,
          { "PPTP counter", "omci.multicastgemiwtp.pptp_counter", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_operational_state,
          { "Operational state", "omci.multicastgemiwtp.operational_state", FT_UINT8, BASE_DEC,
            VALS(multicastgemiwtp_operational_state), 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_gal_profile_pointer,
          { "GAL profile pointer", "omci.multicastgemiwtp.gal_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_not_used_2,
          { "Not used 2", "omci.multicastgemiwtp.not_used_2", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_ipv4_multicast_address_table,
          { "IPv4 multicast address table", "omci.multicastgemiwtp.ipv4_multicast_address_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_multicastgemiwtp_ipv6_multicast_address_table,
          { "IPv6 multicast address table", "omci.multicastgemiwtp.ipv6_multicast_address_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (GEM Port Network CTP connectivity pointer) -> GEM Port
 * Network CTP (268); attribute 3, when nonzero (G.988 notes it is
 * normally unused, kept only for backward compatibility) -> MAC Bridge
 * Service Profile (45); attribute 7 (GAL profile pointer) -> GAL Ethernet
 * Profile (272). Mirrors
 * omci_tools/internal/omci/me.go's DissectMulticastGemIWTP. */
guint
omci_me_multicastgemiwtp_resolve_pointer(const guint32 raw_attrs[16],
                                          omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 268;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }
    if (raw_attrs[2] != OMCI_RAW_UNSET && raw_attrs[2] != 0 && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 45;
        out[n].target_instance = (guint16) raw_attrs[2];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 3;
        n++;
    }
    if (raw_attrs[6] != OMCI_RAW_UNSET && n < OMCI_MAX_POINTERS_PER_ME) {
        out[n].target_me_class = 272;
        out[n].target_instance = (guint16) raw_attrs[6];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 7;
        n++;
    }

    return n;
}
