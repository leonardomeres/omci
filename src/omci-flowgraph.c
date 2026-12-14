/* omci-flowgraph.c
 * Registers an "OMCI" entry in Wireshark's native Statistics -> Flow
 * Graph dialog, so the same Create/Set/Delete/Set Table rows the SVG
 * sequence diagram (omci-svg.c) draws are also browsable there - with
 * click-to-select and double-click-to-jump-to-packet for free, since
 * that is the dialog's own built-in behavior for any registered
 * analysis, not something this plugin has to implement itself.
 *
 * epan/sequence_analysis.h itself isn't shipped by this system's
 * wireshark-dev package (confirmed: not present anywhere under
 * /usr/include, same situation omci-menu.c's own top comment describes
 * for epan/plugin_if.h). Unlike ext_menubar's handful of opaque function
 * pointers, seq_analysis_item_t and seq_analysis_info_t are real structs
 * whose layout must match the running libwireshark exactly - so instead
 * of guessing, their fields below are reproduced byte-for-byte from the
 * public wireshark-4.2.2 tag's epan/sequence_analysis.h (the Wireshark
 * version this build links against; libwireshark17t64 4.2.2-1.1build3).
 * register_seq_analysis() and sequence_analysis_create_sai_with_addresses()
 * are stable, documented, WS_DLL_PUBLIC entry points, confirmed exported
 * by libwireshark.so via `nm -D` - the same check omci-menu.c made for
 * ext_menubar_*. */

#include "omci-flowgraph.h"
#include "omci-sequence.h"

#include <epan/packet.h>
#include <epan/tap.h>
#include <epan/address.h>
#include <glib.h>

#define OMCI_FG_MAX_NUM_NODES 40 /* MAX_NUM_NODES in the real header */

typedef enum _ga_info_type {
    GA_INFO_TYPE_NONE = 0,
    GA_INFO_TYPE_RTP
} ga_info_type;

typedef struct _seq_analysis_item {
    guint32    frame_number;
    address    src_addr;
    guint16    port_src;
    address    dst_addr;
    guint16    port_dst;
    gchar     *frame_label;
    gchar     *time_str;
    gchar     *comment;
    guint16    conv_num;
    unsigned   fg_color;
    unsigned   bg_color;
    gboolean   has_color_filter;
    gboolean   display;
    guint      src_node;
    guint      dst_node;
    guint16    line_style;
    ga_info_type info_type;
    gpointer   info_ptr;
} seq_analysis_item_t;

typedef struct _seq_analysis_info {
    const char *name;
    gboolean    any_addr;
    int         nconv;
    GQueue     *items;
    GHashTable *ht;
    address     nodes[OMCI_FG_MAX_NUM_NODES];
    guint32     num_nodes;
} seq_analysis_info_t;

extern void register_seq_analysis(const char *name, const char *ui_name, const int proto_id,
                                   const char *tap_listener, guint tap_flags, tap_packet_cb tap_func);
extern seq_analysis_item_t *sequence_analysis_create_sai_with_addresses(packet_info *pinfo,
                                                                         seq_analysis_info_t *sainfo);

/* From omci-svg.c: the exact same label text the SVG sequence diagram
 * shows, so a row reads identically in both places. */
void seq_append_class_name(GString *out, guint16 me_class);
const char *seq_op_str(guint8 msg_type);

/* From packet-omci.c: the G.988 clause 11.2.2 Result/Reason text for a
 * failed response, same as the SVG renderer's NOK rows. */
const char *omci_result_code_str(guint8 code);

static tap_packet_status
omci_flowgraph_packet_cb(void *tapdata, packet_info *pinfo, epan_dissect_t *edt _U_,
                          const void *data, tap_flags_t flags _U_)
{
    seq_analysis_info_t *sainfo = (seq_analysis_info_t *) tapdata;
    const omci_sequence_tap_data_t *tap_data = (const omci_sequence_tap_data_t *) data;
    seq_analysis_item_t *item;
    GString *label;
    gboolean is_nok, is_delete_req;

    if (sainfo == NULL || tap_data == NULL || !omci_sequence_is_diagram_msg_type(tap_data->msg_type))
        return TAP_PACKET_DONT_REDRAW;

    /* Allocates the item and fills in src_addr/dst_addr/time_str from
     * pinfo; returns NULL only if this frame somehow has no usable
     * addresses (AT_NONE), which never happens for an OMCI frame. */
    item = sequence_analysis_create_sai_with_addresses(pinfo, sainfo);
    if (item == NULL)
        return TAP_PACKET_DONT_REDRAW;

    is_nok = (tap_data->ak == 1 && tap_data->have_result && tap_data->result_code != 0);
    is_delete_req = (tap_data->ar == 1 && tap_data->msg_type == 6);

    label = g_string_new(NULL);
    seq_append_class_name(label, tap_data->me_class);
    if (tap_data->ar == 1)
        g_string_append_printf(label, " | %s", seq_op_str(tap_data->msg_type));
    else
        g_string_append(label, is_nok ? " | NOK" : " | OK");

    item->frame_number = pinfo->num;
    item->port_src = pinfo->srcport;
    item->port_dst = pinfo->destport;
    item->display = TRUE;
    item->frame_label = g_string_free(label, FALSE); /* hands the buffer to item, matching
                                                        * sequence_analysis_item_free()'s g_free */
    if (is_nok)
        item->comment = g_strdup_printf("Error: %s", omci_result_code_str(tap_data->result_code));

    /* SequenceDiagram::draw() (ui/qt/sequence_diagram.cpp) only reads
     * fg_color/bg_color at all when has_color_filter is set - leaving it
     * FALSE (every other row's default) falls back to black text on
     * ColorUtils::sequenceColor()'s per-conversation band, which is what
     * every normal row above still gets. bg_color must be set too, not
     * left at its zero default: once has_color_filter is on, that fill
     * runs unconditionally, and 0 renders as solid black. White keeps
     * these rows legible and makes them stand out from the plain rows'
     * banded background, with the red text doing the rest. */
    if (is_nok || is_delete_req) {
        item->has_color_filter = TRUE;
        item->fg_color = 0xCC0000;
        item->bg_color = 0xFFFFFF;
    }

    g_queue_push_tail(sainfo->items, item);

    return TAP_PACKET_DONT_REDRAW;
}

void
omci_flowgraph_register(int proto_omci)
{
    /* tap_listener is "omci_sequence" - the same tap omci-sequence.c
     * already registers and dissect_omci() already feeds (see
     * packet-omci.c's omci_sequence_queue() call): a tap can have more
     * than one listener, so this needs no new tap_queue_packet() call
     * anywhere, only this second listener on the existing one. */
    register_seq_analysis("omci", "OMCI", proto_omci, "omci_sequence", 0, omci_flowgraph_packet_cb);
}
