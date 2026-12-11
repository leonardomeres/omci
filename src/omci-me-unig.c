/* omci-me-unig.c
 * Per-attribute dissection for the UNI-G Managed Entity (class 264).
 */

#include "omci-me.h"

void omci_me_unig_register(int proto_omci);
guint omci_me_unig_resolve_pointer(const guint32 raw_attrs[16],
                                    omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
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

/* Attribute 4 (Management capability pointer) -> VEIP (329, 0 means "OMCI
 * management, no pointer"); attribute 5 (Non-OMCI management identifier)
 * -> Large string (157). Mirrors omci_tools' DissectUniG - except its own
 * instance-correlation pointer to whichever PPTP UNI shares this
 * instance's number, which has no attribute value to resolve and is
 * synthesized centrally instead (see
 * omci-relationship.c:sync_unig_pointer()). */
guint
omci_me_unig_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[3] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[3])) {
        out[n].target_me_class = 329;
        out[n].target_instance = (guint16) raw_attrs[3];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 4;
        n++;
    }
    if (raw_attrs[4] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[4])) {
        out[n].target_me_class = 157;
        out[n].target_instance = (guint16) raw_attrs[4];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 5;
        n++;
    }
    return n;
}
