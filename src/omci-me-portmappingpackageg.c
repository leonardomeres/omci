/* omci-me-portmappingpackageg.c
 * Per-attribute dissection for the Port Mapping Package-G Managed Entity
 * (class 297).
 */

#include "omci-me.h"

void omci_me_portmappingpackageg_register(int proto_omci);
const omci_attribute_t *omci_me_portmappingpackageg_attributes(void);

static int hf_portmappingpackageg_max_ports = -1;
static int hf_portmappingpackageg_port_list_1 = -1;
static int hf_portmappingpackageg_port_list_2 = -1;
static int hf_portmappingpackageg_port_list_3 = -1;
static int hf_portmappingpackageg_port_list_4 = -1;
static int hf_portmappingpackageg_port_list_5 = -1;
static int hf_portmappingpackageg_port_list_6 = -1;
static int hf_portmappingpackageg_port_list_7 = -1;
static int hf_portmappingpackageg_port_list_8 = -1;

static const omci_attribute_t portmappingpackageg_attrs[16] = {
    { &hf_portmappingpackageg_max_ports,   1, NULL },
    { &hf_portmappingpackageg_port_list_1, 16, NULL },
    { &hf_portmappingpackageg_port_list_2, 16, NULL },
    { &hf_portmappingpackageg_port_list_3, 16, NULL },
    { &hf_portmappingpackageg_port_list_4, 16, NULL },
    { &hf_portmappingpackageg_port_list_5, 16, NULL },
    { &hf_portmappingpackageg_port_list_6, 16, NULL },
    { &hf_portmappingpackageg_port_list_7, 16, NULL },
    { &hf_portmappingpackageg_port_list_8, 16, NULL },
};

const omci_attribute_t *
omci_me_portmappingpackageg_attributes(void)
{
    return portmappingpackageg_attrs;
}

void
omci_me_portmappingpackageg_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_portmappingpackageg_max_ports,
          { "Max ports", "omci.portmappingpackageg.max_ports", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_1,
          { "Port list 1", "omci.portmappingpackageg.port_list_1", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_2,
          { "Port list 2", "omci.portmappingpackageg.port_list_2", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_3,
          { "Port list 3", "omci.portmappingpackageg.port_list_3", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_4,
          { "Port list 4", "omci.portmappingpackageg.port_list_4", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_5,
          { "Port list 5", "omci.portmappingpackageg.port_list_5", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_6,
          { "Port list 6", "omci.portmappingpackageg.port_list_6", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_7,
          { "Port list 7", "omci.portmappingpackageg.port_list_7", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_portmappingpackageg_port_list_8,
          { "Port list 8", "omci.portmappingpackageg.port_list_8", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
