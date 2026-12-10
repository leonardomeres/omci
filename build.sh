#!/usr/bin/env bash
# Build the OMCI Wireshark plugin and install it to the user-local plugin
# directory, so the real Wireshark GUI/tshark picks up every rebuild
# without needing sudo or a running Wireshark restart... beyond reopening
# the capture (Wireshark only loads plugins at startup).
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

VERS=$(pkg-config --modversion wireshark | cut -d. -f1-2)
PLUGIN_DIR="$HOME/.local/lib/wireshark/plugins/$VERS/epan"

mkdir -p build
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON >/dev/null
cmake --build build -j"$(nproc)"

mkdir -p "$PLUGIN_DIR"
cp build/omci.so "$PLUGIN_DIR/"

echo "Installed to $PLUGIN_DIR/omci.so"
echo "Restart Wireshark (or re-run tshark) to pick it up."
