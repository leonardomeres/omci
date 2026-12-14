# omci-wireshark-plugin

A native C Wireshark dissector (compiled plugin, no Lua required) for ITU-T
G.988 OMCI (ONT Management and Control Interface) traffic.

It understands three capture encapsulations:

- **Ethertype `0x88B5`** — OMCI carried bare as the Ethernet payload.
- **Ethertype `0xA8C8`** (IEEE 1904.2 / TiBIT), with or without an 802.1Q
  VLAN tag — `[OpCode(1)][Vendor(4)][VSSN(4)][OMCI PDU...]`.
- **UDP port 50200** ("Broadcom Aspen" debug wrapper) — a 2-byte type field
  at offset 16 (`0x143a` OLT→ONU, OMCI starts at offset 55; `0x143c`
  ONU→OLT, OMCI starts at offset 53).

Once installed, any of these show up decoded in Wireshark/tshark with no
extra setup — no `init.lua` edits, no Lua plugin install.

## Current scope

Decodes the OMCI PDU header fully: Transaction Correlation ID, Message Type
(with AR/AK flags), Device ID (baseline vs. extended message set), Managed
Entity Class (with name lookup) and Instance. For MIB Upload Next responses,
it also decodes the *reported* ME class/instance embedded in the content,
which is normally far more useful than the outer header's fixed `OntData`/
instance 0.

On top of the header, every one of the 83 standard ITU-T G.988 Managed
Entity classes (vendor-specific classes, ID `0xFF00` and above, are
intentionally excluded) has a dedicated per-attribute dissector, so message
content is broken down field by field instead of shown as raw bytes:

- **Create** requests — every attribute in the create argument list.
- **Set** and **Get** requests/responses — the attribute mask plus each
  attribute's value (values are omitted for a Get request, which only
  carries the mask).
- **MIB Upload Next** responses — the reported ME's attributes, read with
  that ME's own attribute table.
- The **Result/Reason** code carried in every other response (Create,
  Delete, Reboot, etc.), surfaced both in the Info column and as its own
  field.

A class outside that set of 83 still shows as a bare numeric ID, with its
content left as raw bytes.

### Columns and packet list view

Direction (OLT→ONU vs. ONU→OLT, derived from the AK flag rather than from
Ethernet/IP addresses), Message Type, ME Class, Instance and Result are
each exposed as their own field (`omci.direction`, `omci.message_type`,
`omci.me_id`, `omci.me_instance`, `omci.result`), so they can be added as
packet-list columns (right-click any decoded field → **Apply as Column**)
for a view like this:

![Wireshark packet list and attribute tree for an OMCI Set request/response](docs/wireshark-view.png)

## Diagrams

A **Tools → OMCI** menu is added to Wireshark's menubar, with entries that
turn the current capture's OMCI traffic into a diagram: a relationship
graph of the ME instances the capture created, or a sequence diagram of
the Create/Set/Delete/Set Table messages exchanged. That same message
stream is also available in Wireshark's own native Flow Graph dialog.

### Relationship Diagram

**Tools → OMCI → Relationship Diagram (Simplified / Complete)...** renders
every ME instance the capture has created and the pointers between them
(explicit, like a GEM port's T-CONT pointer, and implicit, like a VLAN
Tagging Filter's same-instance-number link to its MAC Bridge Port) as an SVG
graph, opened in your default viewer. Box color shows who created each
instance — OLT, ONU, or ONU-created-then-OLT-Set — and *Simplified* narrows
the graph to the 16 ME classes most relevant to a service's data path;
*Complete* draws every tracked ME and pointer. This mirrors the companion
`omci_tools` Go reporting tool's `GenerateRelationshipDiagram`, rendered
natively in C instead of shelling out to PlantUML/the JVM.

### Sequence Diagram

**Tools → OMCI → Sequence Diagram...** renders the capture's Create, Set,
Delete and Set Table messages, in the order they were sent, as a classic
two-lifeline sequence diagram (OLT on the left, ONU on the right) — again
an SVG opened in your default viewer, so it can be saved, printed or shared
like any other image:

![OMCI sequence diagram, OLT and ONU lifelines with request/response arrows](docs/sequence-diagram.png)

- A solid arrow with a centered `ClassName | OP` label for each request
  (red text for a Delete).
- A dashed arrow back with `ClassName | OK` for a clean acknowledgement, or
  a red `ClassName | NOK` plus the G.988 Result/Reason text underneath for
  a rejected one.
- An ME class outside the dissector's known set still appears, labeled
  `<class id> Unknown ME`, instead of being silently dropped.

Only Create/Set/Delete/Set Table belong on this diagram — Get, MIB
Upload/Reset, Alarms and so on are intentionally left off, matching
omci_tools' own `GenerateSequenceDiagram`.

### Native Flow Graph ("OMCI" flow type)

The same Create/Set/Delete/Set Table messages are also registered as an
**OMCI** entry in Wireshark's own **Statistics → Flow Graph** dialog (set
its "Flow type" dropdown to **OMCI**). Unlike the SVG above, every row here
is already clickable — selecting a row selects that packet, and
double-clicking jumps straight to it in the packet list, since that is the
Flow Graph dialog's own built-in behavior for any registered flow type:

![Wireshark's native Flow Graph dialog, Flow type set to OMCI, with two red NOK rows](docs/flow-graph.png)

Rows use the identical label text and red NOK/Delete styling as the SVG
diagram, and a NOK row's Result/Reason text appears in the dialog's own
Comment column. (Red styling only shows when Wireshark's **View → Colorize
Packet List** is enabled, since that is what the Flow Graph dialog itself
checks before applying a row's color.)

## Building

Requires `libwireshark-dev` (matching your installed Wireshark's major.minor
version), CMake, and a C compiler.

```bash
mkdir -p build && cd build
cmake ..
make
```

This produces `build/omci.so`.

## Installing

```bash
# User-local (no root needed) — path must match your Wireshark version:
mkdir -p ~/.local/lib/wireshark/plugins/$(pkg-config --modversion wireshark | cut -d. -f1-2)/epan
cp build/omci.so ~/.local/lib/wireshark/plugins/$(pkg-config --modversion wireshark | cut -d. -f1-2)/epan/

# Or system-wide:
sudo cmake --install build
```

If this system already has the Lua `omci` dissector enabled remove or disable
it first — it register the same protocol short name (`omci`) and
Wireshark will only use one.