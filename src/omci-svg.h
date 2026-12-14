/* omci-svg.h
 * Renders the per-capture ME relationship store built by omci-relationship.c
 * into a standalone SVG file - no external renderer (PlantUML/Graphviz/JVM)
 * involved, per the plan's "zero external dependency" choice.
 */

#ifndef OMCI_SVG_H
#define OMCI_SVG_H

#include <glib.h>

/* Writes the current capture's OMCI ME relationship diagram, as SVG, to
 * out_path. simplified selects the same curated 16-class subset
 * omci_tools' "simplified" mode uses; FALSE renders every tracked ME
 * class and instance ("complete" mode), same two modes the Go tool
 * offers via GenerateRelationshipDiagram(). Returns FALSE (after calling
 * report_failure() with the reason) if there is nothing to draw yet or
 * the file can't be written. */
gboolean omci_svg_generate(const char *out_path, gboolean simplified);

/* Writes the current capture's OMCI sequence diagram, as SVG, to
 * out_path - one row per Create/Set/Delete/Set Table request and its
 * response, OLT on the left and ONU on the right, in the same visual
 * format as omci_tools' GenerateSequenceDiagram (internal/report/
 * sequence.go), just rendered without PlantUML/the JVM. Returns FALSE
 * (after calling report_failure() with the reason) if there is nothing
 * to draw yet or the file can't be written. */
gboolean omci_svg_generate_sequence(const char *out_path);

#endif /* OMCI_SVG_H */
