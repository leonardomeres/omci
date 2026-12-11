/* omci-me-iphostpmhistorydata.c
 * Per-attribute dissection for the IP Host Performance Monitoring
 * History Data Managed Entity (class 135).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so all attributes are plain counters/values, matching Go's
 * generic fallback.
 */

#include "omci-me.h"

void omci_me_iphostpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_iphostpmhistorydata_attributes(void);

static int hf_iphostpmhistorydata_interval_end_time = -1;
static int hf_iphostpmhistorydata_threshold_data_1_2_id = -1;
static int hf_iphostpmhistorydata_icmp_errors = -1;
static int hf_iphostpmhistorydata_dns_errors = -1;
static int hf_iphostpmhistorydata_dhcp_timeouts = -1;
static int hf_iphostpmhistorydata_ip_address_conflict = -1;
static int hf_iphostpmhistorydata_out_of_memory = -1;
static int hf_iphostpmhistorydata_internal_error = -1;

static const omci_attribute_t iphostpmhistorydata_attrs[16] = {
    { &hf_iphostpmhistorydata_interval_end_time,    1, NULL },
    { &hf_iphostpmhistorydata_threshold_data_1_2_id, 2, NULL, TRUE },
    { &hf_iphostpmhistorydata_icmp_errors,          4, NULL },
    { &hf_iphostpmhistorydata_dns_errors,           4, NULL },
    { &hf_iphostpmhistorydata_dhcp_timeouts,        2, NULL },
    { &hf_iphostpmhistorydata_ip_address_conflict,  2, NULL },
    { &hf_iphostpmhistorydata_out_of_memory,        2, NULL },
    { &hf_iphostpmhistorydata_internal_error,       2, NULL },
};

const omci_attribute_t *
omci_me_iphostpmhistorydata_attributes(void)
{
    return iphostpmhistorydata_attrs;
}

void
omci_me_iphostpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_iphostpmhistorydata_interval_end_time,
          { "Interval end time", "omci.iphostpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_threshold_data_1_2_id,
          { "Threshold data 1/2 id", "omci.iphostpmhistorydata.threshold_data_1_2_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_icmp_errors,
          { "ICMP errors", "omci.iphostpmhistorydata.icmp_errors", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_dns_errors,
          { "DNS errors", "omci.iphostpmhistorydata.dns_errors", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_dhcp_timeouts,
          { "DHCP timeouts", "omci.iphostpmhistorydata.dhcp_timeouts", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_ip_address_conflict,
          { "IP address conflict", "omci.iphostpmhistorydata.ip_address_conflict", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_out_of_memory,
          { "Out of memory", "omci.iphostpmhistorydata.out_of_memory", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_iphostpmhistorydata_internal_error,
          { "Internal error", "omci.iphostpmhistorydata.internal_error", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
