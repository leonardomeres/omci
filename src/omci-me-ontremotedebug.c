/* omci-me-ontremotedebug.c
 * Per-attribute dissection for the ONT Remote Debug
 * Managed Entity (class 158).
 *
 * No dedicated Dissect function exists in the Go source of truth for this
 * class, so attributes are plain, matching Go's generic fallback.
 */

#include "omci-me.h"

void omci_me_ontremotedebug_register(int proto_omci);
const omci_attribute_t *omci_me_ontremotedebug_attributes(void);

static int hf_ontremotedebug_command_format = -1;
static int hf_ontremotedebug_command = -1;
static int hf_ontremotedebug_reply_table = -1;

static const omci_attribute_t ontremotedebug_attrs[16] = {
    { &hf_ontremotedebug_command_format, 1, NULL },
    { &hf_ontremotedebug_command,       25, NULL },
    { &hf_ontremotedebug_reply_table,    4, NULL },
};

const omci_attribute_t *
omci_me_ontremotedebug_attributes(void)
{
    return ontremotedebug_attrs;
}

void
omci_me_ontremotedebug_register(int proto_omci)
{
    static hf_register_info hf[] = {
        { &hf_ontremotedebug_command_format,
          { "Command format", "omci.ontremotedebug.command_format", FT_UINT8, BASE_DEC,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ontremotedebug_command,
          { "Command", "omci.ontremotedebug.command", FT_STRINGZPAD, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
        { &hf_ontremotedebug_reply_table,
          { "Reply table", "omci.ontremotedebug.reply_table", FT_BYTES, BASE_NONE,
            NULL, 0x0, NULL, HFILL } },
    };

    proto_register_field_array(proto_omci, hf, array_length(hf));
}
