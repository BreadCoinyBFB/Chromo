#!/data/data/com.termux/files/usr/bin/bash
# Installs host build tools for Chromo in Termux. Run once.
set -euo pipefail
pkg update -y
pkg install -y clang cmake ninja make git python zip unzip zlib libicu binutils ruby nlohmann-json protobuf gn nodejs
echo "Done. Next: scripts/build-chromo.sh (builds the pinned Ark toolchain and Chromo together)."
