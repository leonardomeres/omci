/* omci-relationship.h
 * Per-capture table of OMCI Managed Entity instances and their pointer
 * relationships, built by a tap listener fed from packet-omci.c. This is
 * the C equivalent of omci_tools' MEStore (internal/report, with
 * ManagedEntity/Pointer defined in internal/definition) - the data layer
 * behind the relationship diagram feature, before any rendering exists.
 */

#ifndef OMCI_RELATIONSHIP_H
#define OMCI_RELATIONSHIP_H

#include <epan/packet.h>
#include "omci-me.h"

/* Who created this ME instance, tracked the same way the existing
 * relationship diagram's legend already shows it (see omci_tools'
 * RelationshipDiagram_BuildClasses): an instance first seen via a MIB
 * Upload Next response was created autonomously by the ONU; one first
 * seen via a Create request came from the OLT; an ONU-created instance
 * later touched by an OLT Set/Set Table is shown as both. */
typedef enum {
    OMCI_CREATED_UNKNOWN = 0,
    OMCI_CREATED_BY_OLT,
    OMCI_CREATED_BY_ONU,
    OMCI_CREATED_BY_BOTH
} omci_created_by_t;

/* One message's worth of relationship-relevant data, queued once per
 * packet from dissect_omci() for any ME class with a known attribute
 * table. */
typedef struct {
    guint16 me_class;
    guint16 me_instance;
    guint8  msg_type;
    guint8  ar;
    guint8  ak;
    guint   pointer_count;
    omci_pointer_t pointers[OMCI_MAX_POINTERS_PER_ME];
    guint32 raw_attrs[16]; /* this message's attribute snapshot, OMCI_RAW_UNSET where unread */
} omci_relationship_tap_data_t;

/* One tracked ME instance, accumulated across every message that touches
 * it over the life of the capture. */
typedef struct {
    guint16 me_class;
    guint16 me_instance;
    omci_created_by_t created_by;
    guint   pointer_count;
    omci_pointer_t pointers[OMCI_MAX_POINTERS_PER_ME];
    /* Latest known value of each attribute, merged in across every
     * message seen for this instance; OMCI_RAW_UNSET where never
     * observed. Used by omci-svg.c for the diagram's per-class content
     * lines (e.g. EVTOCD's TPIDs) - the plain-scalar subset of what
     * omci_tools shows in its box layouts. */
    guint32 raw_attrs[16];
} omci_me_instance_t;

/* Called once from proto_register_omci(). */
void omci_relationship_register_tap(int proto_omci);

/* Called from dissect_omci() after resolving a message's pointers; a
 * no-op (cheap check, no allocation) when nothing is listening. */
void omci_relationship_queue(packet_info *pinfo, const omci_relationship_tap_data_t *data);

/* For the diagram builder (Milestone B): every tracked instance, in
 * first-seen order; NULL before any retap has run. */
wmem_list_t *omci_relationship_get_order(void);
omci_me_instance_t *omci_relationship_lookup(guint16 me_class, guint16 me_instance);

#endif /* OMCI_RELATIONSHIP_H */
