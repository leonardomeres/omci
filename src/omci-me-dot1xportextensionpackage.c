/* omci-me-dot1xportextensionpackage.c
 * Per-attribute dissection for the Dot1X Port Extension Package
 * Managed Entity (class 290).
 */

#include "omci-me.h"

void omci_me_dot1xportextensionpackage_register(int proto_omci);
const omci_attribute_t *omci_me_dot1xportextensionpackage_attributes(void);

static int hf_dot1xportextensionpackage_dot1x_enable = -1;
static int hf_dot1xportextensionpackage_action_register = -1;
static int hf_dot1xportextensionpackage_authenticator_pae_state = -1;
static int hf_dot1xportextensionpackage_backend_authentication_state = -1;
static int hf_dot1xportextensionpackage_admin_controlled_directions = -1;
static int hf_dot1xportextensionpackage_operational_controlled_directions = -1;
static int hf_dot1xportextensionpackage_authenticator_controlled_port_status = -1;
static int hf_dot1xportextensionpackage_quiet_period = -1;
static int hf_dot1xportextensionpackage_server_timeout_period = -1;
static int hf_dot1xportextensionpackage_reauthentication_period = -1;
static int hf_dot1xportextensionpackage_reauthentication_enabled = -1;
static int hf_dot1xportextensionpackage_key_transmission_enabled = -1;

static const value_string dot1xportextensionpackage_is_enabled[] = {
    { 0, "Disabled" },
    { 1, "Enabled" },
    { 0, NULL }
};

static const value_string dot1xportextensionpackage_action_register[] = {
    { 1, "Force re-authentication" },
    { 2, "Force unauthenticated" },
    { 3, "Force authenticated" },
    { 0, NULL }
};

static const value_string dot1xportextensionpackage_authenticator_pae_state[] = {
    { 0, "Initialize" },
    { 1, "Disconnected" },
    { 2, "Connecting" },
    { 3, "Authenticating" },
    { 4, "Authenticated" },
    { 5, "Aborting" },
    { 6, "Held" },
    { 7, "Force auth" },
    { 8, "Force unauth" },
    { 9, "Restart" },
    { 0, NULL }
};

static const value_string dot1xportextensionpackage_backend_authentication_state[] = {
    { 0, "Request" },
    { 1, "Response" },
    { 2, "Success" },
    { 3, "Fail" },
    { 4, "Timeout" },
    { 5, "Idle" },
    { 6, "Initialize" },
    { 0, NULL }
};

static const value_string dot1xportextensionpackage_controlled_directions[] = {
    { 0, "Both directions" },
    { 1, "From subscriber to network" },
    { 0, NULL }
};

static const value_string dot1xportextensionpackage_authenticator_controlled_port_status[] = {
    { 1, "Authorized" },
    { 2, "Unauthorized" },
    { 0, NULL }
};

/* Attributes 8/9/10 (Quiet period / Server timeout period / Reauthentication period): seconds. */
static proto_item *
fmt_dot1xportextensionpackage_seconds(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo _U_,
                                       guint32 offset, guint16 length, int hf_attr)
{
    guint32 raw = tvb_get_ntohs(tvb, offset);
    return proto_tree_add_uint_format_value(tree, hf_attr, tvb, offset, length, raw,
                                             "%u seconds", raw);
}

static const omci_attribute_t dot1xportextensionpackage_attrs[16] = {
    { &hf_dot1xportextensionpackage_dot1x_enable,                          1, NULL },
    { &hf_dot1xportextensionpackage_action_register,                      1, NULL },
    { &hf_dot1xportextensionpackage_authenticator_pae_state,              1, NULL },
    { &hf_dot1xportextensionpackage_backend_authentication_state,         1, NULL },
    { &hf_dot1xportextensionpackage_admin_controlled_directions,          1, NULL },
    { &hf_dot1xportextensionpackage_operational_controlled_directions,    1, NULL },
    { &hf_dot1xportextensionpackage_authenticator_controlled_port_status, 1, NULL },
    { &hf_dot1xportextensionpackage_quiet_period,                         2, fmt_dot1xportextensionpackage_seconds },
    { &hf_dot1xportextensionpackage_server_timeout_period,                2, fmt_dot1xportextensionpackage_seconds },
    { &hf_dot1xportextensionpackage_reauthentication_period,              2, fmt_dot1xportextensionpackage_seconds },
    { &hf_dot1xportextensionpackage_reauthentication_enabled,             1, NULL },
    { &hf_dot1xportextensionpackage_key_transmission_enabled,             1, NULL },
};

const omci_attribute_t *
omci_me_dot1xportextensionpackage_attributes(void)
{
    return dot1xportextensionpackage_attrs;
}

void
omci_me_dot1xportextensionpackage_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_dot1xportextensionpackage_dot1x_enable,
          { "Dot1x Enable", "omci.dot1xportextensionpackage.dot1x_enable", FT_UINT8, BASE_DEC,
            VALS(dot1xportextensionpackage_is_enabled), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_action_register,
          { "Action Register", "omci.dot1xportextensionpackage.action_register", FT_UINT8, BASE_DEC,
            VALS(dot1xportextensionpackage_action_register), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_authenticator_pae_state,
          { "Authenticator PAE State", "omci.dot1xportextensionpackage.authenticator_pae_state",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_authenticator_pae_state), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_backend_authentication_state,
          { "Backend Authentication State", "omci.dot1xportextensionpackage.backend_authentication_state",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_backend_authentication_state), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_admin_controlled_directions,
          { "Admin Controlled Directions", "omci.dot1xportextensionpackage.admin_controlled_directions",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_controlled_directions), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_operational_controlled_directions,
          { "Operational Controlled Directions", "omci.dot1xportextensionpackage.operational_controlled_directions",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_controlled_directions), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_authenticator_controlled_port_status,
          { "Authenticator Controlled Port Status", "omci.dot1xportextensionpackage.authenticator_controlled_port_status",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_authenticator_controlled_port_status), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_quiet_period,
          { "Quiet Period", "omci.dot1xportextensionpackage.quiet_period", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_server_timeout_period,
          { "Server Timeout Period", "omci.dot1xportextensionpackage.server_timeout_period", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_reauthentication_period,
          { "Reauthentication Period", "omci.dot1xportextensionpackage.reauthentication_period", FT_UINT16, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_reauthentication_enabled,
          { "Reauthentication Enabled", "omci.dot1xportextensionpackage.reauthentication_enabled",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_is_enabled), 0x0, NULL, HFILL } },
        { &hf_dot1xportextensionpackage_key_transmission_enabled,
          { "Key transmission Enabled", "omci.dot1xportextensionpackage.key_transmission_enabled",
            FT_UINT8, BASE_DEC, VALS(dot1xportextensionpackage_is_enabled), 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
