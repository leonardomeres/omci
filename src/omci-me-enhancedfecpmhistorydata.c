/* omci-me-enhancedfecpmhistorydata.c
 * Per-attribute dissection for the Enhanced FEC Performance Monitoring
 * History Data Managed Entity (class 453).
 */

#include "omci-me.h"

void omci_me_enhancedfecpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_enhancedfecpmhistorydata_attributes(void);

static int hf_enhancedfecpmhistorydata_interval_end_time = -1;
static int hf_enhancedfecpmhistorydata_threshold_data_64bit_id = -1;
static int hf_enhancedfecpmhistorydata_corrected_bytes = -1;
static int hf_enhancedfecpmhistorydata_corrected_code_words = -1;
static int hf_enhancedfecpmhistorydata_uncorrectable_code_words = -1;
static int hf_enhancedfecpmhistorydata_total_code_words = -1;
static int hf_enhancedfecpmhistorydata_fec_errored_seconds = -1;

static const omci_attribute_t enhancedfecpmhistorydata_attrs[16] = {
    { &hf_enhancedfecpmhistorydata_interval_end_time,        1, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_threshold_data_64bit_id,  2, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_corrected_bytes,          8, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_corrected_code_words,     8, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_uncorrectable_code_words, 8, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_total_code_words,         8, NULL, TRUE },
    { &hf_enhancedfecpmhistorydata_fec_errored_seconds,      2, NULL, TRUE },
};

const omci_attribute_t *
omci_me_enhancedfecpmhistorydata_attributes(void)
{
    return enhancedfecpmhistorydata_attrs;
}

void
omci_me_enhancedfecpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_enhancedfecpmhistorydata_interval_end_time,
          { "Interval end time", "omci.enhancedfecpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_threshold_data_64bit_id,
          { "Threshold data 64-bit id", "omci.enhancedfecpmhistorydata.threshold_data_64bit_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_corrected_bytes,
          { "Corrected bytes", "omci.enhancedfecpmhistorydata.corrected_bytes", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_corrected_code_words,
          { "Corrected code words", "omci.enhancedfecpmhistorydata.corrected_code_words", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_uncorrectable_code_words,
          { "Uncorrectable code words", "omci.enhancedfecpmhistorydata.uncorrectable_code_words", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_total_code_words,
          { "Total code words", "omci.enhancedfecpmhistorydata.total_code_words", FT_UINT64, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_enhancedfecpmhistorydata_fec_errored_seconds,
          { "FEC errored seconds", "omci.enhancedfecpmhistorydata.fec_errored_seconds", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
