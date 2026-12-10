# omci-wireshark-plugin

A native C Wireshark dissector (compiled plugin, no Lua required) for ITU-T
G.988 OMCI (ONT Management and Control Interface) traffic.

It understands the same three capture encapsulations as this project's Go
tooling (`omci_tools/internal/omci/parser.go`):

- **Ethertype `0x88B5`** — OMCI carried bare as the Ethernet payload.
- **Ethertype `0xA8C8`** (IEEE 1904.2 / TiBIT), with or without an 802.1Q
  VLAN tag — `[OpCode(1)][Vendor(4)][VSSN(4)][OMCI PDU...]`.
- **UDP port 50200** ("Broadcom Aspen" debug wrapper) — a 2-byte type field
  at offset 16 (`0x143a` OLT→ONU, OMCI starts at offset 55; `0x143c`
  ONU→OLT, OMCI starts at offset 53).

Once installed, any of these show up decoded in Wireshark/tshark with no
extra setup — no `init.lua` edits, no Lua plugin install.

## Current scope (v1)

Decodes the OMCI PDU header fully: Transaction Correlation ID, Message Type
(with AR/AK flags), Device ID (baseline vs. extended message set), Managed
Entity Class (with name lookup) and Instance. For MIB Upload Next responses,
it also decodes the *reported* ME class/instance embedded in the content,
which is normally far more useful than the outer header's fixed `OntData`/
instance 0.

Message content and trailer bytes are shown as raw bytes — **not** yet
broken down per-attribute. The ME class name table has 83 entries (ported
from `omci_tools/internal/definition/me_class_names.go`, standard ITU-T
G.988 classes only — vendor-specific classes, ID `0xFF00` and above, are
intentionally excluded); classes outside that set show as a bare numeric
ID. Per-ME attribute layouts exist in Lua form already in
`~/Documents/GitHub/omci-wireshark-dissector/other-olt/omci.lua` (the
`omci_def` table) and are a natural source for a v2 that adds attribute
decoding — any vendor-specific entries there should be excluded the same
way.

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

## Credits

ME class names and the three transport encapsulations are ported/adapted
from this project's own prior work: the Go parser in `omci_tools` and the
GPLv2-licensed Lua dissectors in `omci-wireshark-dissector`, themselves
based on the community `omci.lua` (Copyright (C) 2012 Technicolor, Dirk Van
Aken and Olivier Hardouin).
