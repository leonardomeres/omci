/* omci-me-trafficschedulerg.c
 * Per-attribute dissection for the Traffic Scheduler-G Managed Entity
 * (class 278).
 */

#include "omci-me.h"

void omci_me_trafficschedulerg_register(int proto_omci);
const omci_attribute_t *omci_me_trafficschedulerg_attributes(void);

static int hf_trafficschedulerg_tcont_pointer = -1;
static int hf_trafficschedulerg_traffic_scheduler_pointer = -1;
static int hf_trafficschedulerg_policy = -1;
static int hf_trafficschedulerg_priority_weight = -1;

static const value_string trafficschedulerg_policy[] = {
    { 0, "Null" },
    { 1, "Strict priority" },
    { 2, "WRR (weighted round robin)" },
    { 0, NULL }
};

static const omci_attribute_t trafficschedulerg_attrs[16] = {
    { &hf_trafficschedulerg_tcont_pointer,             2, NULL },
    { &hf_trafficschedulerg_traffic_scheduler_pointer, 2, NULL },
    { &hf_trafficschedulerg_policy,                    1, NULL },
    { &hf_trafficschedulerg_priority_weight,           1, NULL },
};

const omci_attribute_t *
omci_me_trafficschedulerg_attributes(void)
{
    return trafficschedulerg_attrs;
}

void
omci_me_trafficschedulerg_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_trafficschedulerg_tcont_pointer,
          { "TCONT pointer", "omci.trafficschedulerg.tcont_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficschedulerg_traffic_scheduler_pointer,
          { "Traffic scheduler pointer", "omci.trafficschedulerg.traffic_scheduler_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_trafficschedulerg_policy,
          { "Policy", "omci.trafficschedulerg.policy", FT_UINT8, BASE_DEC,
            VALS(trafficschedulerg_policy), 0x0, NULL, HFILL } },
        { &hf_trafficschedulerg_priority_weight,
          { "Priority/weight", "omci.trafficschedulerg.priority_weight", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
