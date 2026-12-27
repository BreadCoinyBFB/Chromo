#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
LOG=$(mktemp); trap 'rm -f "$LOG"' EXIT
"$CH" runtime vm object-model-demo | tee "$LOG"
for m in 9.1 9.2 9.3 9.4 9.5 9.6; do grep -q "\[M${m}\].*PASS" "$LOG"; done
grep -q 'field layout and slot offsets: PASS' "$LOG"
grep -q 'field-slot reads and writes: PASS' "$LOG"
grep -q 'declared/dynamic property resolution' "$LOG"
echo '[M9.4-M9.6] Field layout, field access and property acceptance: PASS'
