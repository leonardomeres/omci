/* omci-me-unig.c
 * Per-attribute dissection for the UNI-G Managed Entity (class 264).
 */

#include "omci-me.h"

void omci_me_unig_register(int proto_omci);
const omci_attribute_t *omci_me_unig_attributes(void);

static int hf_unig_deprecated = -1;
static int hf_unig_administrative_state = -1;
static int hf_unig_management_capability = -1;
static int hf_unig_non_omci_management_identifier = -1;
static int hf_unig_relay_agent_options = -1;

static const value_string unig_administrative_state[] = {
    { 0, "Unlocked (Enabled)" },
    { 1, "Locked (Disabled)" },
    { 2, "Shut Down" },
    { 0, NULL }
};

static const value_string unig_management_capability[] = {
    { 0, "OMCI only" },
    { 1, "Non-OMCI only (PPTP may be visible to OMCI read-only, e.g. for PM collection)" },
    { 2, "Both OMCI and non-OMCI" },
    { 0, NULL }
};

/* Attribute 4 (Non-OMCI management identifier): 0 means "OMCI management
 * (default)". */
static proto_item *
fmt_unig_non_omci_management_identifier(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                          guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);

    if (raw == 0) {
        return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                                  "OMCI management. Default (0)");
    }
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw, "%u", raw);
}

static const omci_attribute_t unig_attrs[16] = {
    { &hf_unig_deprecated,                     2, NULL },
    { &hf_unig_administrative_state,           1, NULL },
    { &hf_unig_management_capability,          1, NULL },
    { &hf_unig_non_omci_management_identifier, 2, fmt_unig_non_omci_management_identifier },
    { &hf_unig_relay_agent_options,             2, NULL },
};

const omci_attribute_t *
omci_me_unig_attributes(void)
{
    return unig_attrs;
}

void
omci_me_unig_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_unig_deprecated,
          { "Deprecated", "omci.unig.deprecated", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_unig_administrative_state,
          { "Administrative state", "omci.unig.administrative_state", FT_UINT8, BASE_DEC,
            VALS(unig_administrative_state), 0x0, NULL, HFILL } },
        { &hf_unig_management_capability,
          { "Management capability", "omci.unig.management_capability", FT_UINT8, BASE_DEC,
            VALS(unig_management_capability), 0x0, NULL, HFILL } },
        { &hf_unig_non_omci_management_identifier,
          { "Non-OMCI management identifier", "omci.unig.non_omci_management_identifier", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_unig_relay_agent_options,
          { "Relay agent options", "omci.unig.relay_agent_options", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
