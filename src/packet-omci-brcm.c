/* packet-omci-brcm.c
 * Dissector for the Broadcom "Aspen" debug UDP encapsulation of OMCI,
 * as read by omci_tools/internal/omci/parser.go (ExtractOmciPayload).
 *
 * UDP port 50200 (either side). A 2-byte type field at offset 16 says which
 * direction and how long the debug header is before the OMCI PDU starts:
 *   0x143a -> OLT to ONU, OMCI PDU starts at offset 55
 *   0x143c -> ONU to OLT, OMCI PDU starts at offset 53
 * The rest of the debug header's layout is not yet reverse engineered here;
 * it is shown as opaque bytes.
 */

#include <epan/packet.h>

void proto_register_omci_brcm(void);
void proto_reg_handoff_omci_brcm(void);

static int proto_omci_brcm = -1;

static int hf_brcm_msg_type = -1;
static int hf_brcm_header = -1;

static int ett_omci_brcm = -1;

#define BRCM_ASPEN_UDP_PORT   50200
#define BRCM_TYPE_OFFSET      16
#define BRCM_TYPE_OLT_TO_ONU  0x143a
#define BRCM_TYPE_ONU_TO_OLT  0x143c
#define BRCM_HEADER_LEN_OLT_TO_ONU 55
#define BRCM_HEADER_LEN_ONU_TO_OLT 53

static const value_string brcm_msg_types[] = {
    { BRCM_TYPE_OLT_TO_ONU, "OLT to ONU" },
    { BRCM_TYPE_ONU_TO_OLT, "ONU to OLT" },
    { 0, NULL }
};

static dissector_handle_t omci_handle;

static int
dissect_omci_brcm(tvbuff_t *tvb, packet_info *pinfo, proto_tree *tree, void *data _U_)
{
    guint16 msg_type;
    guint32 header_len;
    tvbuff_t *next_tvb;
    proto_item *ti;
    proto_tree *subtree;

    if (tvb_reported_length(tvb) < BRCM_TYPE_OFFSET + 2)
        return 0;

    msg_type = tvb_get_ntohs(tvb, BRCM_TYPE_OFFSET);

    if (msg_type == BRCM_TYPE_OLT_TO_ONU) {
        header_len = BRCM_HEADER_LEN_OLT_TO_ONU;
    } else if (msg_type == BRCM_TYPE_ONU_TO_OLT) {
        header_len = BRCM_HEADER_LEN_ONU_TO_OLT;
    } else {
        return 0;
    }

    if (tvb_reported_length(tvb) < header_len)
        return 0;

    col_set_str(pinfo->cinfo, COL_PROTOCOL, "OMCI-ASPEN");
    col_clear(pinfo->cinfo, COL_INFO);

    ti = proto_tree_add_item(tree, proto_omci_brcm, tvb, 0, header_len, ENC_NA);
    subtree = proto_item_add_subtree(ti, ett_omci_brcm);
    proto_tree_add_item(subtree, hf_brcm_msg_type, tvb, BRCM_TYPE_OFFSET, 2, ENC_BIG_ENDIAN);
    proto_tree_add_item(subtree, hf_brcm_header, tvb, 0, header_len, ENC_NA);

    col_add_fstr(pinfo->cinfo, COL_INFO, "%s debug wrapper",
                 val_to_str_const(msg_type, brcm_msg_types, "Unknown"));

    next_tvb = tvb_new_subset_remaining(tvb, header_len);
    call_dissector(omci_handle, next_tvb, pinfo, tree);

    return tvb_reported_length(tvb);
}

void
proto_register_omci_brcm(void)
{
    static hf_register_info hf[] = {
        { &hf_brcm_msg_type,
          { "Direction/Type", "omci_aspen.msg_type", FT_UINT16, BASE_HEX,
            VALS(brcm_msg_types), 0x0, NULL, HFILL } },
        { &hf_brcm_header,
          { "Debug Header", "omci_aspen.header", FT_BYTES, BASE_NONE,
            NULL, 0x0, "Broadcom Aspen debug header, not yet fully decoded", HFILL } },
    };

    static int *ett[] = {
        &ett_omci_brcm,
    };

    proto_omci_brcm = proto_register_protocol("Broadcom Aspen OMCI Debug Encapsulation",
                                               "OMCI-ASPEN", "omci_aspen");
    proto_register_field_array(proto_omci_brcm, hf, array_length(hf));
    proto_register_subtree_array(ett, array_length(ett));
}

void
proto_reg_handoff_omci_brcm(void)
{
    dissector_handle_t brcm_handle = create_dissector_handle(dissect_omci_brcm, proto_omci_brcm);
    dissector_add_uint("udp.port", BRCM_ASPEN_UDP_PORT, brcm_handle);
    omci_handle = find_dissector("omci");
}
