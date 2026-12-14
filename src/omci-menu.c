/* omci-menu.c
 * Adds Tools -> OMCI -> Relationship Diagram... to Wireshark's menubar via
 * the stable ext_menubar plugin-if API - no Qt/C++ or internal ui/qt
 * headers needed. The callback renders the current capture's store
 * (omci-relationship.c) to SVG (omci-svg.c) and opens it in the OS's
 * default viewer, the one unavoidable "external" step without embedding a
 * renderer widget (a native Qt canvas is a possible later Tier 2, out of
 * scope for this plan).
 *
 * epan/plugin_if.h itself isn't included here: on this build it drags in
 * cfile.h -> epan/dfilter/dfilter.h -> "dfilter-loc.h", a generated bison
 * header the installed wireshark-dev package doesn't ship (confirmed: not
 * present anywhere under /usr/include). The three ext_menubar_* entry
 * points used below are stable, documented WS_DLL_PUBLIC API exported by
 * libwireshark.so (confirmed via `nm -D`) - declaring their signatures by
 * hand works around the missing header without touching anything that
 * needs cfile.h's types. */
#include <glib.h>
#include <wsutil/report_message.h>

#include "omci-svg.h"

void omci_menu_register(int proto_omci);

typedef struct _ext_menubar_t ext_menu_t;
typedef enum { EXT_MENUBAR_GTK_GUI, EXT_MENUBAR_QT_GUI } ext_menubar_gui_type;
typedef void (*ext_menubar_action_cb)(ext_menubar_gui_type gui_type, gpointer gui_object, gpointer user_data);

extern ext_menu_t *ext_menubar_register_menu(int proto_id, const gchar *menulabel, gboolean is_plugin);
extern ext_menu_t *ext_menubar_set_parentmenu(ext_menu_t *menu, const gchar *parentmenu);
extern void ext_menubar_add_entry(ext_menu_t *parent_menu, const gchar *label, const gchar *tooltip,
                                   ext_menubar_action_cb callback, gpointer user_data);

static void
open_in_viewer(const char *path)
{
    GError *error = NULL;
    gchar *cmd;

#if defined(_WIN32)
    cmd = g_strdup_printf("cmd /c start \"\" \"%s\"", path);
#elif defined(__APPLE__)
    cmd = g_strdup_printf("open \"%s\"", path);
#else
    cmd = g_strdup_printf("xdg-open \"%s\"", path);
#endif

    if (!g_spawn_command_line_async(cmd, &error)) {
        report_warning("omci: rendered %s but could not open a viewer for it: %s",
                        path, error ? error->message : "unknown error");
        if (error != NULL)
            g_error_free(error);
    }
    g_free(cmd);
}

static void
relationship_diagram_run(gboolean simplified)
{
    /* No capture-loaded check here (that would need ws_info_t, which
     * pulls in the same broken cfile.h chain described above): instead,
     * omci_svg_generate() already reports and bails out cleanly when the
     * relationship store is empty, which is also true whenever no
     * capture has been opened. */
    char *path = g_strdup_printf("%s%comci_relationship.svg", g_get_tmp_dir(), G_DIR_SEPARATOR);

    if (omci_svg_generate(path, simplified))
        open_in_viewer(path);
    g_free(path);
}

static void
relationship_diagram_simplified_cb(ext_menubar_gui_type gui_type _U_, gpointer gui_object _U_, gpointer user_data _U_)
{
    relationship_diagram_run(TRUE);
}

static void
relationship_diagram_complete_cb(ext_menubar_gui_type gui_type _U_, gpointer gui_object _U_, gpointer user_data _U_)
{
    relationship_diagram_run(FALSE);
}

static void
sequence_diagram_cb(ext_menubar_gui_type gui_type _U_, gpointer gui_object _U_, gpointer user_data _U_)
{
    /* Same no-capture-loaded handling as relationship_diagram_run():
     * omci_svg_generate_sequence() reports and bails out cleanly when
     * nothing has been seen yet. */
    char *path = g_strdup_printf("%s%comci_sequence.svg", g_get_tmp_dir(), G_DIR_SEPARATOR);

    if (omci_svg_generate_sequence(path))
        open_in_viewer(path);
    g_free(path);
}

void
omci_menu_register(int proto_omci)
{
    ext_menu_t *menu = ext_menubar_register_menu(proto_omci, "OMCI", TRUE);

    ext_menubar_set_parentmenu(menu, "Tools");

    ext_menubar_add_entry(menu, "Relationship Diagram (Simplified)...",
                           "Draw the curated ME relationship diagram for the current capture",
                           relationship_diagram_simplified_cb, NULL);
    ext_menubar_add_entry(menu, "Relationship Diagram (Complete)...",
                           "Draw every tracked ME and pointer for the current capture",
                           relationship_diagram_complete_cb, NULL);
    ext_menubar_add_entry(menu, "Sequence Diagram...",
                           "Draw the OLT/ONU Create, Set, Delete and Set Table message sequence for the current capture",
                           sequence_diagram_cb, NULL);
}
