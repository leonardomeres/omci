/* omci-me-equipmentprotectionprofile.c
 * Per-attribute dissection for the Equipment Protection Profile
 * Managed Entity (class 159).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so attributes are plain, matching Go's generic fallback.
 */

#include "omci-me.h"

void omci_me_equipmentprotectionprofile_register(int proto_omci);
const omci_attribute_t *omci_me_equipmentprotectionprofile_attributes(void);

static int hf_equipmentprotectionprofile_protect_slot_1_2 = -1;
static int hf_equipmentprotectionprofile_working_slots = -1;
static int hf_equipmentprotectionprofile_protect_status_1_2 = -1;
static int hf_equipmentprotectionprofile_revertive_ind = -1;
static int hf_equipmentprotectionprofile_wait_to_restore_time = -1;

static const omci_attribute_t equipmentprotectionprofile_attrs[16] = {
    { &hf_equipmentprotectionprofile_protect_slot_1_2,     2, NULL, TRUE },
    { &hf_equipmentprotectionprofile_working_slots,        8, NULL, TRUE },
    { &hf_equipmentprotectionprofile_protect_status_1_2,   2, NULL },
    { &hf_equipmentprotectionprofile_revertive_ind,        1, NULL, TRUE },
    { &hf_equipmentprotectionprofile_wait_to_restore_time, 1, NULL, TRUE },
};

const omci_attribute_t *
omci_me_equipmentprotectionprofile_attributes(void)
{
    return equipmentprotectionprofile_attrs;
}

void
omci_me_equipmentprotectionprofile_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_equipmentprotectionprofile_protect_slot_1_2,
          { "Protect slot 1, protect slot 2", "omci.equipmentprotectionprofile.protect_slot_1_2",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_equipmentprotectionprofile_working_slots,
          { "Working slots", "omci.equipmentprotectionprofile.working_slots", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_equipmentprotectionprofile_protect_status_1_2,
          { "Protect status 1, protect status 2", "omci.equipmentprotectionprofile.protect_status_1_2",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_equipmentprotectionprofile_revertive_ind,
          { "Revertive ind", "omci.equipmentprotectionprofile.revertive_ind", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_equipmentprotectionprofile_wait_to_restore_time,
          { "Wait to restore time", "omci.equipmentprotectionprofile.wait_to_restore_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
