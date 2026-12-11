/* omci-me-authenticationsecuritymethod.c
 * Per-attribute dissection for the Authentication Security Method
 * Managed Entity (class 148).
 */

#include "omci-me.h"

void omci_me_authenticationsecuritymethod_register(int proto_omci);
const omci_attribute_t *omci_me_authenticationsecuritymethod_attributes(void);

static int hf_authenticationsecuritymethod_validation_scheme = -1;
static int hf_authenticationsecuritymethod_username_1 = -1;
static int hf_authenticationsecuritymethod_password = -1;
static int hf_authenticationsecuritymethod_realm = -1;
static int hf_authenticationsecuritymethod_username_2 = -1;

static const value_string authenticationsecuritymethod_validation_scheme[] = {
    { 0, "Validation disabled" },
    { 1, "Validate using MD5 digest authentication as defined in IETF RFC 2617" },
    { 3, "Validate using basic authentication as defined in IETF RFC 2617" },
    { 0, NULL }
};

static const omci_attribute_t authenticationsecuritymethod_attrs[16] = {
    { &hf_authenticationsecuritymethod_validation_scheme, 1, NULL },
    { &hf_authenticationsecuritymethod_username_1,       25, NULL },
    { &hf_authenticationsecuritymethod_password,         25, NULL },
    { &hf_authenticationsecuritymethod_realm,            25, NULL },
    { &hf_authenticationsecuritymethod_username_2,       25, NULL },
};

const omci_attribute_t *
omci_me_authenticationsecuritymethod_attributes(void)
{
    return authenticationsecuritymethod_attrs;
}

void
omci_me_authenticationsecuritymethod_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_authenticationsecuritymethod_validation_scheme,
          { "Validation scheme", "omci.authenticationsecuritymethod.validation_scheme", FT_UINT8, BASE_DEC,
            VALS(authenticationsecuritymethod_validation_scheme), 0x0, NULL, HFILL } },
        { &hf_authenticationsecuritymethod_username_1,
          { "Username 1", "omci.authenticationsecuritymethod.username_1", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_authenticationsecuritymethod_password,
          { "Password", "omci.authenticationsecuritymethod.password", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_authenticationsecuritymethod_realm,
          { "Realm", "omci.authenticationsecuritymethod.realm", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_authenticationsecuritymethod_username_2,
          { "Username 2", "omci.authenticationsecuritymethod.username_2", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
