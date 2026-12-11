/* omci-me-thresholddata1.c
 * Per-attribute dissection for the Threshold Data 1 Managed Entity
 * (class 273).
 */

#include "omci-me.h"

void omci_me_thresholddata1_register(int proto_omci);
const omci_attribute_t *omci_me_thresholddata1_attributes(void);

static int hf_thresholddata1_threshold_value_1 = -1;
static int hf_thresholddata1_threshold_value_2 = -1;
static int hf_thresholddata1_threshold_value_3 = -1;
static int hf_thresholddata1_threshold_value_4 = -1;
static int hf_thresholddata1_threshold_value_5 = -1;
static int hf_thresholddata1_threshold_value_6 = -1;
static int hf_thresholddata1_threshold_value_7 = -1;

static const omci_attribute_t thresholddata1_attrs[16] = {
    { &hf_thresholddata1_threshold_value_1, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_2, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_3, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_4, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_5, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_6, 4, NULL, TRUE },
    { &hf_thresholddata1_threshold_value_7, 4, NULL, TRUE },
};

const omci_attribute_t *
omci_me_thresholddata1_attributes(void)
{
    return thresholddata1_attrs;
}

void
omci_me_thresholddata1_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_thresholddata1_threshold_value_1,
          { "Threshold value 1", "omci.thresholddata1.threshold_value_1", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_2,
          { "Threshold value 2", "omci.thresholddata1.threshold_value_2", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_3,
          { "Threshold value 3", "omci.thresholddata1.threshold_value_3", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_4,
          { "Threshold value 4", "omci.thresholddata1.threshold_value_4", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_5,
          { "Threshold value 5", "omci.thresholddata1.threshold_value_5", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_6,
          { "Threshold value 6", "omci.thresholddata1.threshold_value_6", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata1_threshold_value_7,
          { "Threshold value 7", "omci.thresholddata1.threshold_value_7", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
