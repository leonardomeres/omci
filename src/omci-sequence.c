/* omci-sequence.c
 * Builds the per-capture, frame-ordered list of OMCI messages the
 * sequence diagram renders from. Kept deliberately simple next to
 * omci-relationship.c: no per-instance merging, no pointer resolution -
 * just "keep this message, in order", matching the Go tool's own
 * sequence.go, which does nothing fancier than append a line per
 * qualifying packet as it walks the capture.
 */

#include "omci-sequence.h"

#include <epan/tap.h>
#include <epan/wmem_scopes.h>
#include <wsutil/wslog.h>

static int omci_sequence_tap_id = -1;

static wmem_list_t *sequence_events = NULL;

/* Same reset_cb/lazy-allocate split as omci-relationship.c's
 * relationship_reset_cb: tshark's default single-pass read never runs a
 * reset_cb before packets start arriving, so the list is allocated the
 * first time anything is actually queued instead. */
static void
sequence_reset_cb(void *tapdata _U_)
{
    sequence_events = NULL;
}

/* Matches omci_tools' GenerateSequenceDiagram: only Create, Set, Delete
 * and Set Table belong on the diagram - every other message type
 * (Get, MIB Upload/Reset, Alarm, ...) is silently skipped, same as the
 * Go tool's `if omciPacket.MessageType == CREATE || SET || DELETE ||
 * SET_TABLE` guard. Not static: omci-flowgraph.c's own tap listener (a
 * second, independent listener on the same "omci_sequence" tap) needs
 * the identical filter, since tap dispatch hands every message to every
 * listener regardless of what any other listener keeps. */
gboolean
omci_sequence_is_diagram_msg_type(guint8 msg_type)
{
    switch (msg_type) {
    case 4:  /* Create */
    case 6:  /* Delete */
    case 8:  /* Set */
    case 29: /* Set Table */
        return TRUE;
    default:
        return FALSE;
    }
}

static tap_packet_status
sequence_packet_cb(void *tapdata _U_, packet_info *pinfo _U_, epan_dissect_t *edt _U_,
                    const void *data, tap_flags_t flags _U_)
{
    const omci_sequence_tap_data_t *tap_data = (const omci_sequence_tap_data_t *) data;
    omci_sequence_event_t *ev;

    if (tap_data == NULL || !omci_sequence_is_diagram_msg_type(tap_data->msg_type))
        return TAP_PACKET_DONT_REDRAW;

    if (sequence_events == NULL)
        sequence_events = wmem_list_new(wmem_file_scope());

    ev = wmem_new(wmem_file_scope(), omci_sequence_event_t);
    ev->frame_num    = tap_data->frame_num;
    ev->me_class     = tap_data->me_class;
    ev->me_instance  = tap_data->me_instance;
    ev->msg_type     = tap_data->msg_type;
    ev->ar           = tap_data->ar;
    ev->ak           = tap_data->ak;
    ev->have_result  = tap_data->have_result;
    ev->result_code  = tap_data->result_code;
    wmem_list_append(sequence_events, ev);

    return TAP_PACKET_DONT_REDRAW;
}

void
omci_sequence_queue(packet_info *pinfo, const omci_sequence_tap_data_t *data)
{
    omci_sequence_tap_data_t *copy;

    if (!have_tap_listener(omci_sequence_tap_id))
        return;

    copy = wmem_new(pinfo->pool, omci_sequence_tap_data_t);
    *copy = *data;
    tap_queue_packet(omci_sequence_tap_id, pinfo, copy);
}

wmem_list_t *
omci_sequence_get_events(void)
{
    return sequence_events;
}

void
omci_sequence_register_tap(int proto_omci _U_)
{
    GString *error;

    omci_sequence_tap_id = register_tap("omci_sequence");

    error = register_tap_listener("omci_sequence", NULL, NULL, 0,
                                   sequence_reset_cb, sequence_packet_cb, NULL, NULL);
    if (error != NULL) {
        ws_warning("omci: failed to register sequence tap listener: %s", error->str);
        g_string_free(error, TRUE);
    }
}
