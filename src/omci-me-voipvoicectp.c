/* omci-me-voipvoicectp.c
 * Per-attribute dissection for the VoIP Voice CTP
 * Managed Entity (class 139).
 */

#include "omci-me.h"

void omci_me_voipvoicectp_register(int proto_omci);
guint omci_me_voipvoicectp_resolve_pointer(const guint32 raw_attrs[16],
                                            omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);
const omci_attribute_t *omci_me_voipvoicectp_attributes(void);

static int hf_voipvoicectp_user_protocol_pointer = -1;
static int hf_voipvoicectp_pptp_pointer = -1;
static int hf_voipvoicectp_voip_media_profile_pointer = -1;
static int hf_voipvoicectp_signalling_code = -1;

static const value_string voipvoicectp_signalling_code[] = {
    { 1, "Loop start" },
    { 2, "Ground start" },
    { 3, "Loop reverse battery" },
    { 4, "Coin first" },
    { 5, "Dial tone first" },
    { 6, "Multi-party" },
    { 0, NULL }
};

static const omci_attribute_t voipvoicectp_attrs[16] = {
    { &hf_voipvoicectp_user_protocol_pointer,     2, NULL, TRUE },
    { &hf_voipvoicectp_pptp_pointer,              2, NULL, TRUE },
    { &hf_voipvoicectp_voip_media_profile_pointer, 2, NULL, TRUE },
    { &hf_voipvoicectp_signalling_code,           1, NULL, TRUE },
};

const omci_attribute_t *
omci_me_voipvoicectp_attributes(void)
{
    return voipvoicectp_attrs;
}

void
omci_me_voipvoicectp_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_voipvoicectp_user_protocol_pointer,
          { "User protocol pointer", "omci.voipvoicectp.user_protocol_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipvoicectp_pptp_pointer,
          { "PPTP pointer", "omci.voipvoicectp.pptp_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipvoicectp_voip_media_profile_pointer,
          { "VoIP media profile pointer", "omci.voipvoicectp.voip_media_profile_pointer", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_voipvoicectp_signalling_code,
          { "Signalling code", "omci.voipvoicectp.signalling_code", FT_UINT8, BASE_DEC,
            VALS(voipvoicectp_signalling_code), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}

/* Attribute 2 (PPTP pointer) -> PPTP POTS UNI (53); attribute 3 (VoIP
 * media profile pointer) -> VoIP media profile (142). Mirrors omci_tools'
 * DissectVoipVoiceCtp - except attribute 1 (signaling pointer), whose
 * target class there depends on looking up a VoIP Config Data instance's
 * already-resolved protocol attribute from a different ME entirely
 * (SIP -> SIP User Data, H.248 -> MGC Config Data); that's a cross-
 * instance, cross-attribute lookup this resolver signature has no way to
 * express (it only ever sees this one instance's own raw attribute
 * values), so it's left unresolved rather than guessing one protocol. */
guint
omci_me_voipvoicectp_resolve_pointer(const guint32 raw_attrs[16], omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME])
{
    guint n = 0;

    if (raw_attrs[1] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[1])) {
        out[n].target_me_class = 53;
        out[n].target_instance = (guint16) raw_attrs[1];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 2;
        n++;
    }
    if (raw_attrs[2] != OMCI_RAW_UNSET && !omci_pointer_is_null(raw_attrs[2])) {
        out[n].target_me_class = 142;
        out[n].target_instance = (guint16) raw_attrs[2];
        out[n].explicit_pointer = TRUE;
        out[n].direction = OMCI_PTR_DIR_NONE;
        out[n].source_attr = 3;
        n++;
    }
    return n;
}
