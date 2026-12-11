/* omci-me-networkaddress.c
 * Per-attribute dissection for the Network Address
 * Managed Entity (class 137).
 */

#include "omci-me.h"

void omci_me_networkaddress_register(int proto_omci);
guint omci_me_networkaddress_resolve_pointer(const guint32 raw_attrs[16],
                                              omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_networkaddress_attributes(void);

static int hf_networkaddress_security_pointer = -1;
static int hf_networkaddress_address_pointer = -1;

/* Attribute 1 (Security pointer): 0xFFFF = no security attributes defined. */
static proto_item *
fmt_networkaddress_security_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                     guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(
            tree, hf_attr, tvb, offset, length, raw,
            "%u. Security attributes are not defined for this network address", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

/* Attribute 2 (Address pointer): 0xFFFF = no network address defined. */
static proto_item *
fmt_networkaddress_address_pointer(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                    guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    if (raw == 0xFFFF) {
        return proto_tree_add_uint_format_value(
            tree, hf_attr, tvb, offset, length, raw,
            "%u. No network address is defined", raw);
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t networkaddress_attrs[16] = {
    { &hf_networkaddress_security_pointer, 2, fmt_networkaddress_security_pointer, TRUE },
    { &hf_networkaddress_address_pointer,  2, fmt_networkaddress_address_pointer, TRUE },
};

const omci_attribute_t *
omci_me_networkaddress_attributes(void)
{
    return networkaddress_attrs;
}

void
omci_me_networkaddress_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_networkaddress_security_pointer,
          { "Security pointer", "omci.networkaddress.security_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_networkaddress_address_pointer,
          { "Address pointer", "omci.networkaddress.address_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 1 (Security pointer) -> Authentication Security Method (148);
 * attribute 2 (String pointer) -> Large String (157). Mirrors omci_tools'
 * DissectNetworkAddress. */
guint
omci_me_networkaddress_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[0])) {
        out[n].target_me_class = 148;
        out[n].target_instance = (guint16) raw_attrs[0];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 1;
        n++;
    }
    if (raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[1])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    return n;
}
