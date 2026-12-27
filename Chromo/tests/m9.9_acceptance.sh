#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
LOG=$(mktemp); trap 'rm -f "$LOG"' EXIT
"$CH" runtime vm object-model-demo | tee "$LOG"
for m in 9.7 9.8 9.9; do grep -q "\[M${m}\].*PASS" "$LOG"; done
grep -q 'object model demo: PASS' "$LOG"
echo '[M9.7-M9.9] Static fields, inheritance and runtime type acceptance: PASS'
