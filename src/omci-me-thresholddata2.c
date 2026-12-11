/* omci-me-thresholddata2.c
 * Per-attribute dissection for the Threshold Data 2 Managed Entity
 * (class 274).
 */

#include "omci-me.h"

void omci_me_thresholddata2_register(int proto_omci);
const omci_attribute_t *omci_me_thresholddata2_attributes(void);

static int hf_thresholddata2_threshold_value_8 = -1;
static int hf_thresholddata2_threshold_value_9 = -1;
static int hf_thresholddata2_threshold_value_10 = -1;
static int hf_thresholddata2_threshold_value_11 = -1;
static int hf_thresholddata2_threshold_value_12 = -1;
static int hf_thresholddata2_threshold_value_13 = -1;
static int hf_thresholddata2_threshold_value_14 = -1;

static const omci_attribute_t thresholddata2_attrs[16] = {
    { &hf_thresholddata2_threshold_value_8,  4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_9,  4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_10, 4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_11, 4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_12, 4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_13, 4, NULL, TRUE },
    { &hf_thresholddata2_threshold_value_14, 4, NULL, TRUE },
};

const omci_attribute_t *
omci_me_thresholddata2_attributes(void)
{
    return thresholddata2_attrs;
}

void
omci_me_thresholddata2_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_thresholddata2_threshold_value_8,
          { "Threshold value 8", "omci.thresholddata2.threshold_value_8", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_9,
          { "Threshold value 9", "omci.thresholddata2.threshold_value_9", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_10,
          { "Threshold value 10", "omci.thresholddata2.threshold_value_10", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_11,
          { "Threshold value 11", "omci.thresholddata2.threshold_value_11", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_12,
          { "Threshold value 12", "omci.thresholddata2.threshold_value_12", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_13,
          { "Threshold value 13", "omci.thresholddata2.threshold_value_13", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_thresholddata2_threshold_value_14,
          { "Threshold value 14", "omci.thresholddata2.threshold_value_14", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
