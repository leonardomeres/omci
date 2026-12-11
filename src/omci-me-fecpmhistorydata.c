/* omci-me-fecpmhistorydata.c
 * Per-attribute dissection for the FEC PM History Data Managed Entity
 * (class 312).
 */

#include "omci-me.h"

void omci_me_fecpmhistorydata_register(int proto_omci);
const omci_attribute_t *omci_me_fecpmhistorydata_attributes(void);

static int hf_fecpmhistorydata_interval_end_time = -1;
static int hf_fecpmhistorydata_threshold_data_id = -1;
static int hf_fecpmhistorydata_corrected_bytes = -1;
static int hf_fecpmhistorydata_corrected_code_words = -1;
static int hf_fecpmhistorydata_uncorrectable_code_words = -1;
static int hf_fecpmhistorydata_total_code_words = -1;
static int hf_fecpmhistorydata_fec_seconds = -1;

static const omci_attribute_t fecpmhistorydata_attrs[16] = {
    { &hf_fecpmhistorydata_interval_end_time,        1, NULL },
    { &hf_fecpmhistorydata_threshold_data_id,        2, NULL, TRUE },
    { &hf_fecpmhistorydata_corrected_bytes,          4, NULL },
    { &hf_fecpmhistorydata_corrected_code_words,     4, NULL },
    { &hf_fecpmhistorydata_uncorrectable_code_words, 4, NULL },
    { &hf_fecpmhistorydata_total_code_words,         4, NULL },
    { &hf_fecpmhistorydata_fec_seconds,              2, NULL },
};

const omci_attribute_t *
omci_me_fecpmhistorydata_attributes(void)
{
    return fecpmhistorydata_attrs;
}

void
omci_me_fecpmhistorydata_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_fecpmhistorydata_interval_end_time,
          { "Interval end time", "omci.fecpmhistorydata.interval_end_time", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_threshold_data_id,
          { "Threshold data 1/2 id", "omci.fecpmhistorydata.threshold_data_id", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_corrected_bytes,
          { "Corrected bytes", "omci.fecpmhistorydata.corrected_bytes", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_corrected_code_words,
          { "Corrected code words", "omci.fecpmhistorydata.corrected_code_words", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_uncorrectable_code_words,
          { "Uncorrectable code words", "omci.fecpmhistorydata.uncorrectable_code_words", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_total_code_words,
          { "Total code words", "omci.fecpmhistorydata.total_code_words", FT_UINT32, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_fecpmhistorydata_fec_seconds,
          { "FEC seconds", "omci.fecpmhistorydata.fec_seconds", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
