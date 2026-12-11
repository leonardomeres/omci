---
name: omci-me-dissector
description: Add per-attribute dissection for one more G.988 Managed Entity (ME) to this Wireshark OMCI plugin, following the ANI-G pattern. Use when asked to "add/implement/port dissection for ME <name/class>", "decode <ME>'s attributes", or to support another Managed Entity class.
---

# Adding a Managed Entity's attribute dissection

This repo already has the generic framework (one shared mask-walker +
dispatch table in `src/packet-omci.c`, shared types in `src/omci-me.h`) and
one worked example (`src/omci-me-anig.c`, ANI-G / class 263). Adding another
ME is almost entirely additive: one new file, two lines wired into
`packet-omci.c`, one line in `CMakeLists.txt`. Read `src/omci-me-anig.c`
first — it is the reference implementation for everything below.

## Source of truth: the Go tool, not the Lua dissectors

Base attribute names, lengths and value semantics on
`omci_tools/internal/omci/me.go` (the `DissectXxx` function for this ME) and
`omci_tools/internal/definition/manage_entities.go` (the ME's `Attributes`
map — name + length + `set-by-create` flag) and `attributes.go` (enum/value
maps like `IsEnabled`, `ArcOption`, `AdministrativeState`, etc.). This
project's standing decision is that the Go tool is more current than the
older Lua dissectors under `omci-wireshark-dissector/`; don't port from Lua.

**Exclude vendor-specific content.** Skip any `Dissect*` function or
attribute that is vendor-specific rather than standard ITU-T G.988 (e.g.
`DissectAdtnSourceMacAddressMatch` is Adtran-specific — there will be others
as more MEs are ported). This mirrors the existing exclusion of FiberHome/
vendor-range ME classes from `omci-me-class-names.inc`. If unsure whether
something is a vendor extension, ask rather than guessing.

**Never trust the Go source blindly, and don't trust your own first guess
either.** `DissectAniG`'s attributes 15/16 looked fine at a glance but are
actually silently broken (`BytesToSignedInt()` only handles 2-byte input, so
it always returns 0 for these 1-byte attributes — always reports `0.0 dBm`
regardless of the real byte). My own first replacement guess (mirror
attributes 11/12: unsigned byte, `0xFF` sentinel, ÷2.0) was also wrong — it
produced `Lower > Upper` on real traffic, which is physically backwards for
a threshold pair. The actual answer (signed byte) only became clear by
checking real captures. So: when a value's encoding is remotely ambiguous
(sign, scale, sentinel, bit order), don't ship your first plausible formula.
Validate it (see "Validating a value's encoding" below), and if it stays
ambiguous after that, surface the specific evidence (exact pcap path, frame
number, raw bytes, the competing interpretations) and ask — don't guess
silently. **Leave `omci_tools` itself untouched** even when you find a real
bug there — report it, don't fix it, unless separately asked to.

## File structure for one ME

Create `src/omci-me-<name>.c` (lowercase, matching the ME's common short
name, e.g. `omci-me-unig.c` for UNI-G). It needs:

1. `#include "omci-me.h"` and forward declarations of the two functions this
   file exposes (see `omci-me-anig.c` for the exact pattern):
   - `void omci_me_<name>_register(int proto_omci);` — registers this ME's
     `hf_register_info` array into the shared `omci` protocol. No `ett` of
     its own is needed; the generic walker owns one shared subtree.
   - `const omci_attribute_t *omci_me_<name>_attributes(void);` — returns a
     pointer to a `static const omci_attribute_t[16]` table, index 0 =
     attribute #1 ... index 15 = attribute #16 (the G.988 attribute mask is
     always 16 bits; an ME with fewer attributes just leaves the unused
     trailing slots as `{ NULL, 0, NULL }`).
2. One `static int hf_<name>_<attr> = -1;` per attribute, registered with hf
   name `omci.<name>.<attr_snake_case>`.
3. For attributes that are a plain integer or a simple enum lookup, no
   formatter is needed — just give the hf field `VALS(some_value_string)`
   (ported from the Go `attributes.go` map of the same meaning) and let the
   generic walker's default `proto_tree_add_item` path handle it. Only write
   a custom formatter function (`omci_attr_formatter_t`) for attributes
   needing real value transformation: scaled units, signed/unsigned
   decisions, sentinel values, or conditional text (see `fmt_anig_*` in
   `omci-me-anig.c` for three different shapes of this).
4. The `static const omci_attribute_t <name>_attrs[16] = { ... }` table
   itself, and the two exported functions. Each entry is
   `{ &hf_xxx, length, formatter, set_by_create }` — `set_by_create` (from
   the Go `AttributeDetails.SetByCreate` field for that attribute) controls
   whether a Create request shows this attribute; it can be omitted
   (defaults to `FALSE` via zero-init) for every attribute that isn't
   set-by-create, so most existing entries only ever had 3 fields and don't
   need touching.

## Wiring it into the core dissector

In `src/packet-omci.c`:

1. Forward-declare the new ME's two functions near the top (next to the
   ANI-G ones).
2. Add one line to `omci_me_table[]`: `{ <class id>, omci_me_<name>_attributes },`.
3. Call `omci_me_<name>_register(proto_omci);` in `proto_register_omci()`,
   next to the existing `omci_me_anig_register(proto_omci);` call.

Nothing else in `packet-omci.c` needs to change — the message-type framing
(where the attribute mask and values sit for Set/Get/MIB-Upload-Next) is
already generic and ME-agnostic. One thing to know about but not re-solve:
for MIB Upload Next responses, the dispatch already looks up the attribute
table by the *reported* ME class embedded in the content, not the outer
header's (always `OntData`) class — that bug is already fixed in the shared
code, a new ME file doesn't need to do anything about it.

In `CMakeLists.txt`, add `src/omci-me-<name>.c` to the `add_library(omci
MODULE ...)` file list.

## What the generic framework does NOT yet handle

If the ME or the testing you do needs any of these, that's new work in the
shared framework (`packet-omci.c`), not something to special-case inside one
ME's file — flag it rather than hacking around it locally:

- **Alarm** (224-bit alarm bitmap, different shape entirely) and
  **Attribute Value Change** framing.
- **Set Table** (repeated table rows) and **Get Current Data**.
- The **extended message set**'s content framing, which may differ from the
  baseline offsets the walker currently assumes.

## Build and test loop

```bash
cd /home/leonardo/Documents/GitHub/open_source/omci/build
make
```

Test in an isolated plugin directory first, never the real environment,
so a mistake can't disrupt the user's actual Wireshark setup or collide with
the still-active Lua plugins on this machine:

```bash
# Use this session's own scratchpad directory, not the project tree.
VERS=$(pkg-config --modversion wireshark | cut -d. -f1-2)
PLUGDIR="$SCRATCHPAD/plugintest2"   # reuse across a session if it already exists
mkdir -p "$PLUGDIR/$VERS/epan"
cp build/omci.so "$PLUGDIR/$VERS/epan/"
WIRESHARK_PLUGIN_DIR="$PLUGDIR" tshark -r <capture.pcap> -Y "omci.me_class==<class id>" -V
```

Find real traffic for the new ME across the pcaps already on this machine
(`~/Downloads/*.pcap*`, `~/Documents/GPON/OMCI_PCAP_Samples/`,
`~/*.pcap`, `~/Documents/GitHub/omci_tools/*.pcap`) rather than relying on a
single file — this project has dozens of real captures from many vendors,
and cross-checking several is what caught the ANI-G 15/16 bug. A quick
survey:

```bash
for f in <candidate files>; do
  tshark -r "$f" -Y "omci.me_class==<class id>" -T fields -e omci.message_type -e omci.ak 2>/dev/null | sort | uniq -c
done
```

Only install into the real `~/.local/lib/wireshark/plugins/<ver>/epan/`
(or ask before touching the system-wide plugin dir) once the isolated tests
look right.

## Validating a value's encoding when it's ambiguous

When a formula's correctness isn't obvious from the Go source alone (it was
wrong once already), use real data as the tiebreaker, cheapest check first:

1. **Internal consistency within one ME instance.** Lower/Upper pairs,
   min/max pairs, etc. have an ordering constraint that's a free correctness
   check: if one interpretation ever produces `Lower > Upper` and another
   never does, that's strong evidence, as seen with ANI-G attributes 15/16.
2. **Physical plausibility.** GPON optical levels are roughly -30 to +10
   dBm; timestamps, counters and similar fields have sane ranges too. A
   formula that produces three-digit "dBm" values is a sign something's off.
3. **Cross-capture consistency.** The same configured value (e.g. a
   provisioning default) tends to repeat identically across many unrelated
   captures from different vendors. Sweep broadly
   (`find ~/Downloads ~/Documents/GPON/OMCI_PCAP_Samples -iname "*.pcap*"`,
   loop `tshark -Y "omci.me_class==<N>"` with `-T fields` over all of them)
   rather than trusting one file — a wrong formula is more likely to show an
   outlier or a contradiction somewhere in a large, diverse sample than in
   one or two files.

If, after this, two interpretations are both still plausible, stop and ask —
report the exact pcap path, frame number, raw bytes and the competing
readings, the same way the ANI-G 15/16 question was raised.
