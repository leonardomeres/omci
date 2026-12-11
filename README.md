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

If this system already has the Lua `omci`/`omci_brcm` dissectors enabled
(e.g. from `~/Documents/GitHub/omci-wireshark-dissector`), remove or disable
them first — both register the same protocol short name (`omci`) and
Wireshark will only use one.