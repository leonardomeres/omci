/* omci-me-galethernetprofile.c
 * Per-attribute dissection for the GAL Ethernet Profile Managed Entity
 * (class 272).
 */

#include "omci-me.h"

void omci_me_galethernetprofile_register(int proto_omci);
const omci_attribute_t *omci_me_galethernetprofile_attributes(void);

static int hf_galethernetprofile_maximum_gem_payload_size = -1;

static proto_item *
fmt_galethernetprofile_bytes(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                              guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                              "%u bytes", raw);
}

static const omci_attribute_t galethernetprofile_attrs[16] = {
    { &hf_galethernetprofile_maximum_gem_payload_size, 2, fmt_galethernetprofile_bytes, TRUE },
};

const omci_attribute_t *
omci_me_galethernetprofile_attributes(void)
{
    return galethernetprofile_attrs;
}

void
omci_me_galethernetprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_galethernetprofile_maximum_gem_payload_size,
          { "Maximum GEM payload size", "omci.galethernetprofile.maximum_gem_payload_size", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
