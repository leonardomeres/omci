/* omci-me-protectiondata.c
 * Per-attribute dissection for the Protection Data Managed Entity
 * (class 279).
 */

#include "omci-me.h"

void omci_me_protectiondata_register(int proto_omci);
const omci_attribute_t *omci_me_protectiondata_attributes(void);

static int hf_protectiondata_working_anig_pointer = -1;
static int hf_protectiondata_protection_anig_pointer = -1;
static int hf_protectiondata_protection_type = -1;
static int hf_protectiondata_revertive_ind = -1;
static int hf_protectiondata_wait_to_restore_time = -1;
static int hf_protectiondata_switching_guard_time = -1;

static const omci_attribute_t protectiondata_attrs[16] = {
    { &hf_protectiondata_working_anig_pointer,    2, NULL },
    { &hf_protectiondata_protection_anig_pointer, 2, NULL },
    { &hf_protectiondata_protection_type,         2, NULL },
    { &hf_protectiondata_revertive_ind,           1, NULL },
    { &hf_protectiondata_wait_to_restore_time,    1, NULL },
    { &hf_protectiondata_switching_guard_time,    2, NULL },
};

const omci_attribute_t *
omci_me_protectiondata_attributes(void)
{
    return protectiondata_attrs;
}

void
omci_me_protectiondata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_protectiondata_working_anig_pointer,
          { "Working ANI-G pointer", "omci.protectiondata.working_anig_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_protectiondata_protection_anig_pointer,
          { "Protection ANI-G pointer", "omci.protectiondata.protection_anig_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_protectiondata_protection_type,
          { "Protection type", "omci.protectiondata.protection_type", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_protectiondata_revertive_ind,
          { "Revertive ind", "omci.protectiondata.revertive_ind", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_protectiondata_wait_to_restore_time,
          { "Wait to restore time", "omci.protectiondata.wait_to_restore_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_protectiondata_switching_guard_time,
          { "Switching guard time", "omci.protectiondata.switching_guard_time", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
