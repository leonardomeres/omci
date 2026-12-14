/* omci-me.h
 * Shared types for per-Managed-Entity attribute dissection.
 *
 * Each ME gets its own file (e.g. omci-me-anig.c) exposing a table of 16
 * omci_attribute_t entries (index 0 = attribute #1 ... index 15 = attribute
 * #16, matching the G.988 16-bit attribute mask) and a registration
 * function. The generic mask-driven walker that uses this table lives in
 * packet-omci.c, so a new ME file only ever needs to supply data plus,
 * where a plain value isn't enough (scaled units, special sentinel values),
 * a small formatter callback.
 */

#ifndef OMCI_ME_H
#define OMCI_ME_H

#include <epan/packet.h>

typedef proto_item *(*omci_attr_formatter_t)(proto_tree *tree, tvbuff_t *tvb, packet_info *pinfo,
                                              guint32 offset, guint16 length, int hf_attr);

/* Optional, parallel to `formatter`: for an attribute too wide for the
 * relationship tap's plain guint32 scalar capture (read_raw_attr_value in
 * packet-omci.c only handles lengths 1-4) - a list or table attribute -
 * but still wanted by the SVG relationship diagram's per-class content
 * lines (see omci-svg.c's add_special_content). Returns the same decoded
 * text the Wireshark tree already shows via `formatter` (e.g. one "Entry
 * N: ..." line per entry, newline-separated), allocated from pinfo->pool
 * so it only needs to outlive this one packet's dissection; the
 * relationship tap (omci-relationship.c) copies anything it wants to
 * keep into wmem_file_scope() itself. NULL for every attribute that
 * doesn't need this. */
typedef gchar *(*omci_attr_text_capture_t)(tvbuff_t *tvb, packet_info *pinfo,
                                            guint32 offset, guint16 length);

typedef struct {
    int *hf;                         /* &hf_xxx; read *after* proto_register_field_array
                                       * has filled it in, never captured by value */
    guint16 length;                  /* attribute length in bytes, per G.988 */
    omci_attr_formatter_t formatter; /* optional; NULL = plain proto_tree_add_item */
    gboolean set_by_create;          /* TRUE if a Create request carries this attribute;
                                       * omitted (FALSE) entries default from zero-init,
                                       * so existing tables need no change to add this. */
    omci_attr_text_capture_t raw_text_capture; /* optional; omitted (NULL) entries default
                                                 * from zero-init, same as set_by_create above. */
} omci_attribute_t;

/* Pointer/relationship support, used by the OMCI relationship diagram
 * feature (see omci-relationship.c). A handful of MEs carry attributes
 * that are themselves a reference to another ME instance (an "ME
 * pointer", in G.988's own terms); omci_pointer_resolver_t lets a ME file
 * declare which of its attributes are pointers and to what, mirroring the
 * per-attribute logic every G.988 ME clause already documents.
 *
 * OMCI_RAW_UNSET marks an attribute that either wasn't present in the
 * message being processed, or is wider than 4 bytes (never the case for a
 * pointer attribute, which G.988 always defines as a 2-byte ME instance
 * number). */
#define OMCI_RAW_UNSET           0xFFFFFFFFU
#define OMCI_MAX_POINTERS_PER_ME 10

typedef enum {
    OMCI_PTR_DIR_NONE = 0,
    OMCI_PTR_DIR_UP
} omci_pointer_direction_t;

typedef struct {
    guint16 target_me_class;
    guint16 target_instance;
    gboolean explicit_pointer;    /* FALSE = implicit */
    omci_pointer_direction_t direction;
    /* 1-based attribute number this pointer's value came from. Lets the
     * relationship store (omci-relationship.c) merge pointers from
     * different messages per attribute instead of replacing an
     * instance's whole pointer list every time any message resolves at
     * least one pointer - otherwise a later message that only touches
     * some OTHER attribute (e.g. a Set on an unrelated traffic
     * descriptor pointer) would wipe out a perfectly valid pointer an
     * earlier Create already resolved for this one. */
    guint8 source_attr;
} omci_pointer_t;

/* `raw_attrs` holds every attribute value already captured for one ME
 * instance from a single Create/Set/MIB-Upload-Next message: a 16-entry
 * array indexed attr_num - 1, OMCI_RAW_UNSET where that attribute wasn't
 * present. Returns how many entries of `out` (capacity
 * OMCI_MAX_POINTERS_PER_ME) were filled in. */
typedef guint (*omci_pointer_resolver_t)(const guint32 raw_attrs[16],
                                          omci_pointer_t out[OMCI_MAX_POINTERS_PER_ME]);

/* G.988 universally uses a pointer value of 0 or 0xFFFF to mean "no
 * instance configured" (omci_tools checks the same two values before
 * drawing an edge, e.g. RelationshipDiagram_BuildPointers). A resolver
 * should never turn one of these into a pointer to class X instance 0:
 * besides being meaningless, a later message that only re-reports a
 * still-unconfigured pointer like this must not look like new
 * information that overwrites a previously resolved real pointer (see
 * merge_pointers() in omci-relationship.c). */
static inline gboolean
omci_pointer_is_null(guint32 raw_value)
{
    return raw_value == 0 || raw_value == 0xFFFF;
}

#endif /* OMCI_ME_H */
