#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
python3 scripts/m17.9-r5-evidence-gate.py --root "$HOME/Chromo"
