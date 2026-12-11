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

typedef struct {
    int *hf;                         /* &hf_xxx; read *after* proto_register_field_array
                                       * has filled it in, never captured by value */
    guint16 length;                  /* attribute length in bytes, per G.988 */
    omci_attr_formatter_t formatter; /* optional; NULL = plain proto_tree_add_item */
    gboolean set_by_create;          /* TRUE if a Create request carries this attribute;
                                       * omitted (FALSE) entries default from zero-init,
                                       * so existing tables need no change to add this. */
} omci_attribute_t;

#endif /* OMCI_ME_H */
