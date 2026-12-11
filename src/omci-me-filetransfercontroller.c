/* omci-me-filetransfercontroller.c
 * Per-attribute dissection for the File Transfer Controller
 * Managed Entity (class 318).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so attributes are plain, matching Go's generic fallback.
 */

#include "omci-me.h"

void omci_me_filetransfercontroller_register(int proto_omci);
const omci_attribute_t *omci_me_filetransfercontroller_attributes(void);

static int hf_filetransfercontroller_supported_transfer_protocols = -1;
static int hf_filetransfercontroller_file_type = -1;
static int hf_filetransfercontroller_file_instance = -1;
static int hf_filetransfercontroller_local_file_name_pointer = -1;
static int hf_filetransfercontroller_network_address_pointer = -1;
static int hf_filetransfercontroller_file_transfer_trigger = -1;
static int hf_filetransfercontroller_file_transfer_status = -1;
static int hf_filetransfercontroller_gem_iwtp_pointer = -1;
static int hf_filetransfercontroller_undersize_packets = -1;
static int hf_filetransfercontroller_vlan = -1;
static int hf_filetransfercontroller_file_size = -1;
static int hf_filetransfercontroller_directory_listing_table = -1;

static const omci_attribute_t filetransfercontroller_attrs[16] = {
    { &hf_filetransfercontroller_supported_transfer_protocols, 2, NULL },
    { &hf_filetransfercontroller_file_type,                    2, NULL },
    { &hf_filetransfercontroller_file_instance,                2, NULL },
    { &hf_filetransfercontroller_local_file_name_pointer,      2, NULL },
    { &hf_filetransfercontroller_network_address_pointer,      2, NULL },
    { &hf_filetransfercontroller_file_transfer_trigger,        1, NULL },
    { &hf_filetransfercontroller_file_transfer_status,         1, NULL },
    { &hf_filetransfercontroller_gem_iwtp_pointer,              2, NULL },
    { &hf_filetransfercontroller_undersize_packets,             2, NULL },
    { &hf_filetransfercontroller_vlan,                          2, NULL },
    { &hf_filetransfercontroller_file_size,                     4, NULL },
    { &hf_filetransfercontroller_directory_listing_table,      25, NULL },
};

const omci_attribute_t *
omci_me_filetransfercontroller_attributes(void)
{
    return filetransfercontroller_attrs;
}

void
omci_me_filetransfercontroller_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_filetransfercontroller_supported_transfer_protocols,
          { "Supported transfer protocols", "omci.filetransfercontroller.supported_transfer_protocols",
            FT_UINT16, BASE_HEX, NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_file_type,
          { "File type", "omci.filetransfercontroller.file_type", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_file_instance,
          { "File instance", "omci.filetransfercontroller.file_instance", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_local_file_name_pointer,
          { "Local file name pointer", "omci.filetransfercontroller.local_file_name_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_network_address_pointer,
          { "Network address pointer", "omci.filetransfercontroller.network_address_pointer",
            FT_UINT16, BASE_DEC, NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_file_transfer_trigger,
          { "File transfer trigger", "omci.filetransfercontroller.file_transfer_trigger", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_file_transfer_status,
          { "File transfer status", "omci.filetransfercontroller.file_transfer_status", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_gem_iwtp_pointer,
          { "GEM IWTP pointer", "omci.filetransfercontroller.gem_iwtp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_undersize_packets,
          { "Undersize Packets", "omci.filetransfercontroller.undersize_packets", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_vlan,
          { "VLAN", "omci.filetransfercontroller.vlan", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_file_size,
          { "File size", "omci.filetransfercontroller.file_size", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_filetransfercontroller_directory_listing_table,
          { "Directory listing table", "omci.filetransfercontroller.directory_listing_table",
            FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
