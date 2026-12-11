/* omci-me-trafficschedulerg.c
 * Per-attribute dissection for the Traffic Scheduler-G Managed Entity
 * (class 278).
 */

#include "omci-me.h"

void omci_me_trafficschedulerg_register(int proto_omci);
const omci_attribute_t *omci_me_trafficschedulerg_attributes(void);
guint omci_me_trafficschedulerg_resolve_pointer(const guint32 raw_attrs[16],
                                                 omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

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

/* Attribute 1 (TCONT pointer) -> T-CONT (262); attribute 2 (Traffic
 * scheduler pointer) -> another Traffic Scheduler-G (278), for cascaded
 * schedulers. Mirrors omci_tools/internal/omci/me.go's
 * DissectTrafficScheduler. */
guint
omci_me_trafficschedulerg_resolve_pointer(const guint32 raw_attrs[16],
                                           omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint count = 0;

    if (raw_attrs[0] != OMCI_RAW_UNSET) {
        out[count].target_me_class = 262;
        out[count].target_instance = (guint16) raw_attrs[0];
        out[count].explicit_pointer = TRUE;
        out[count].direction = OMCI_PTR_DIR_NONE;
        out[count].source_attr = 1;
        count++;
    }
    if (raw_attrs[1] != OMCI_RAW_UNSET) {
        out[count].target_me_class = 278;
        out[count].target_instance = (guint16) raw_attrs[1];
        out[count].explicit_pointer = TRUE;
        out[count].direction = OMCI_PTR_DIR_NONE;
        out[count].source_attr = 2;
        count++;
    }
    return count;
}
