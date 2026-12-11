/* omci-me-largestring.c
 * Per-attribute dissection for the Large String
 * Managed Entity (class 157).
 */

#include "omci-me.h"

void omci_me_largestring_register(int proto_omci);
const omci_attribute_t *omci_me_largestring_attributes(void);

static int hf_largestring_number_of_parts = -1;
static int hf_largestring_part_1 = -1;
static int hf_largestring_part_2 = -1;
static int hf_largestring_part_3 = -1;
static int hf_largestring_part_4 = -1;
static int hf_largestring_part_5 = -1;
static int hf_largestring_part_6 = -1;
static int hf_largestring_part_7 = -1;
static int hf_largestring_part_8 = -1;
static int hf_largestring_part_9 = -1;
static int hf_largestring_part_10 = -1;
static int hf_largestring_part_11 = -1;
static int hf_largestring_part_12 = -1;
static int hf_largestring_part_13 = -1;
static int hf_largestring_part_14 = -1;
static int hf_largestring_part_15 = -1;

static const omci_attribute_t largestring_attrs[16] = {
    { &hf_largestring_number_of_parts, 1, NULL },
    { &hf_largestring_part_1,         25, NULL },
    { &hf_largestring_part_2,         25, NULL },
    { &hf_largestring_part_3,         25, NULL },
    { &hf_largestring_part_4,         25, NULL },
    { &hf_largestring_part_5,         25, NULL },
    { &hf_largestring_part_6,         25, NULL },
    { &hf_largestring_part_7,         25, NULL },
    { &hf_largestring_part_8,         25, NULL },
    { &hf_largestring_part_9,         25, NULL },
    { &hf_largestring_part_10,        25, NULL },
    { &hf_largestring_part_11,        25, NULL },
    { &hf_largestring_part_12,        25, NULL },
    { &hf_largestring_part_13,        25, NULL },
    { &hf_largestring_part_14,        25, NULL },
    { &hf_largestring_part_15,        25, NULL },
};

const omci_attribute_t *
omci_me_largestring_attributes(void)
{
    return largestring_attrs;
}

void
omci_me_largestring_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_largestring_number_of_parts,
          { "Number of parts", "omci.largestring.number_of_parts", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_1,
          { "Part 1", "omci.largestring.part_1", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_2,
          { "Part 2", "omci.largestring.part_2", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_3,
          { "Part 3", "omci.largestring.part_3", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_4,
          { "Part 4", "omci.largestring.part_4", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_5,
          { "Part 5", "omci.largestring.part_5", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_6,
          { "Part 6", "omci.largestring.part_6", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_7,
          { "Part 7", "omci.largestring.part_7", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_8,
          { "Part 8", "omci.largestring.part_8", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_9,
          { "Part 9", "omci.largestring.part_9", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_10,
          { "Part 10", "omci.largestring.part_10", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_11,
          { "Part 11", "omci.largestring.part_11", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_12,
          { "Part 12", "omci.largestring.part_12", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_13,
          { "Part 13", "omci.largestring.part_13", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_14,
          { "Part 14", "omci.largestring.part_14", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
        { &hf_largestring_part_15,
          { "Part 15", "omci.largestring.part_15", FT_STRINGZPAD, BASE_NONE, NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
