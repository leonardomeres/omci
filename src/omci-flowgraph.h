/* omci-flowgraph.h
 * Feeds the same Create/Set/Delete/Set Table message stream the SVG
 * sequence diagram (omci-svg.c) draws into Wireshark's own native
 * Statistics -> Flow Graph dialog, via the public register_seq_analysis()
 * API - every row there is already clickable (selects the packet) and
 * double-click-able (jumps to it in the packet list), which a
 * standalone SVG opened in an external viewer has no way to do.
 */

#ifndef OMCI_FLOWGRAPH_H
#define OMCI_FLOWGRAPH_H

/* Called once from proto_register_omci(). */
void omci_flowgraph_register(int proto_omci);

#endif /* OMCI_FLOWGRAPH_H */
