/* plugin.c
 * Plugin registration glue for the OMCI dissector bundle.
 * Registers three protocols from one shared library:
 *   - omci        : the core ITU-T G.988 OMCI PDU dissector
 *   - omci_tibit  : IEEE 1904.2 (TiBIT) encapsulation, ethertype 0xA8C8
 *   - omci_brcm   : Broadcom "Aspen" debug UDP encapsulation, port 50200
 */

#include <gmodule.h>
#include <epan/proto.h>
#include <ws_version.h>

#include "moduleinfo.h"

void proto_register_omci(void);
void proto_reg_handoff_omci(void);
void proto_register_omci_tibit(void);
void proto_reg_handoff_omci_tibit(void);
void proto_register_omci_brcm(void);
void proto_reg_handoff_omci_brcm(void);

#ifndef ENABLE_STATIC
WS_DLL_PUBLIC_DEF const gchar plugin_version[] = PLUGIN_VERSION;
WS_DLL_PUBLIC_DEF const int plugin_want_major = WIRESHARK_VERSION_MAJOR;
WS_DLL_PUBLIC_DEF const int plugin_want_minor = WIRESHARK_VERSION_MINOR;

WS_DLL_PUBLIC void plugin_register(void);

void
plugin_register(void)
{
    static proto_plugin plug_omci;
    static proto_plugin plug_tibit;
    static proto_plugin plug_brcm;

    plug_omci.register_protoinfo = proto_register_omci;
    plug_omci.register_handoff   = proto_reg_handoff_omci;
    proto_register_plugin(&plug_omci);

    plug_tibit.register_protoinfo = proto_register_omci_tibit;
    plug_tibit.register_handoff   = proto_reg_handoff_omci_tibit;
    proto_register_plugin(&plug_tibit);

    plug_brcm.register_protoinfo = proto_register_omci_brcm;
    plug_brcm.register_handoff   = proto_reg_handoff_omci_brcm;
    proto_register_plugin(&plug_brcm);
}
#endif
