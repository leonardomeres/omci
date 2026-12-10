/* packet-omci-tibit.c
 * Dissector for the IEEE 1904.2 (TiBIT) OMCI encapsulation.
 * Ethertype 0xA8C8, optionally carried inside an 802.1Q VLAN tag.
 *
 * Layout: [OpCode(1)][Vendor(4, ASCII)][VSSN(4)][OMCI PDU...]
 * OpCode 0x03 is a TiBIT control frame, not an OMCI message.
 */

#include <epan/packet.h>

void proto_register_omci_tibit(void);
void proto_reg_handoff_omci_tibit(void);

static int proto_omci_tibit = -1;

static int hf_tibit_opcode = -1;
static int hf_tibit_vendor = -1;
static int hf_tibit_vssn = -1;

static int ett_omci_tibit = -1;

#define TIBIT_HEADER_LEN 9
#define TIBIT_OPCODE_CONTROL 0x03

static dissector_handle_t omci_handle;

static int
dissect_omci_tibit(tvbuff_t *tvb, packet_info *pinfo, proto_tree *tree, void *data _U_)
{
    guint8 opcode;
    tvbuff_t *next_tvb;
    proto_item *ti;
    proto_tree *subtree;

    if (tvb_reported_length(tvb) < TIBIT_HEADER_LEN)
        return 0;

    opcode = tvb_get_guint8(tvb, 0);

    col_set_str(pinfo->cinfo, COL_PROTOCOL, "TiBIT");
    col_clear(pinfo->cinfo, COL_INFO);

    ti = proto_tree_add_item(tree, proto_omci_tibit, tvb, 0, TIBIT_HEADER_LEN, ENC_NA);
    subtree = proto_item_add_subtree(ti, ett_omci_tibit);
    proto_tree_add_item(subtree, hf_tibit_opcode, tvb, 0, 1, ENC_BIG_ENDIAN);
    proto_tree_add_item(subtree, hf_tibit_vendor, tvb, 1, 4, ENC_ASCII);
    proto_tree_add_item(subtree, hf_tibit_vssn, tvb, 5, 4, ENC_BIG_ENDIAN);

    if (opcode == TIBIT_OPCODE_CONTROL) {
        col_set_str(pinfo->cinfo, COL_INFO, "TiBIT control frame (not OMCI)");
        return TIBIT_HEADER_LEN;
    }

    next_tvb = tvb_new_subset_remaining(tvb, TIBIT_HEADER_LEN);
    call_dissector(omci_handle, next_tvb, pinfo, tree);

    return tvb_reported_length(tvb);
}

void
proto_register_omci_tibit(void)
{
    static hf_register_info hf[] = {
        { &hf_tibit_opcode,
          { "OpCode", "omci_tibit.opcode", FT_UINT8, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tibit_vendor,
          { "Vendor", "omci_tibit.vendor", FT_STRING, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_tibit_vssn,
          { "VSSN", "omci_tibit.vssn", FT_UINT32, BASE_HEX,
            NULL, 0x0, NULL, HFILL } },
    };

    static int *ett[] = {
        &ett_omci_tibit,
    };

    proto_omci_tibit = proto_register_protocol("IEEE 1904.2 (TiBIT) OMCI Encapsulation",
                                                "TiBIT-OMCI", "omci_tibit");
    proto_register_field_array(proto_omci_tibit, hf, array_length(hf));
    proto_register_subtree_array(ett, array_length(ett));
}

void
proto_reg_handoff_omci_tibit(void)
{
    dissector_handle_t tibit_handle = create_dissector_handle(dissect_omci_tibit, proto_omci_tibit);
    dissector_add_uint("ethertype", 0xA8C8, tibit_handle);
    omci_handle = find_dissector("omci");
}
