/* omci-sequence.h
 * Per-capture, frame-ordered log of the OMCI request/response messages
 * that belong on a sequence diagram - the C equivalent of omci_tools'
 * GenerateSequenceDiagram (internal/report/sequence.go) building its
 * `sequence []string` by walking packets in order. Unlike
 * omci-relationship.c's store, this is not merged or deduplicated per ME
 * instance: every qualifying message is kept as its own event, in the
 * order it was seen, since a sequence diagram's whole point is showing
 * each exchange on its own row.
 */

#ifndef OMCI_SEQUENCE_H
#define OMCI_SEQUENCE_H

#include <epan/packet.h>

/* One message queued from dissect_omci(), before any filtering - the
 * sequence tap listener (omci-sequence.c) is the one that decides
 * whether msg_type belongs on the diagram, same division of labor as
 * omci-relationship.c's tap_data vs. its packet callback. */
typedef struct {
    guint32  frame_num;
    guint16  me_class;
    guint16  me_instance;
    guint8   msg_type;
    guint8   ar;
    guint8   ak;
    gboolean have_result;
    guint8   result_code;
} omci_sequence_tap_data_t;

/* Called once from proto_register_omci(). */
void omci_sequence_register_tap(int proto_omci);

/* Shared with omci-flowgraph.c: TRUE for the same Create/Set/Delete/Set
 * Table subset this file's own tap listener keeps. */
gboolean omci_sequence_is_diagram_msg_type(guint8 msg_type);

/* Called from dissect_omci() for every message, request or response,
 * regardless of ME class or content length; a no-op (cheap check, no
 * allocation) when nothing is listening. */
void omci_sequence_queue(packet_info *pinfo, const omci_sequence_tap_data_t *data);

/* One kept event, in arrival order. */
typedef struct {
    guint32 frame_num;
    guint16 me_class;
    guint16 me_instance;
    guint8  msg_type;
    guint8  ar;
    guint8  ak;
    gboolean have_result;
    guint8  result_code;
} omci_sequence_event_t;

/* For the diagram builder: every kept event, in the order its message
 * was seen; NULL before any retap has run. */
wmem_list_t *omci_sequence_get_events(void);

#endif /* OMCI_SEQUENCE_H */
