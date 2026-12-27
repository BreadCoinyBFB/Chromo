#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
INSPECT=$("$CH" lifecycle m11-inspect)
printf '%s\n' "$INSPECT"
printf '%s\n' "$INSPECT" | grep -q 'Ability model.*declared, initialized, started'
printf '%s\n' "$INSPECT" | grep -q 'ArkTS execution.*requires supported ABC execution'
BASE=$("$CH" lifecycle m11-demo)
printf '%s\n' "$BASE"
for milestone in M11.1 M11.2 M11.3; do printf '%s\n' "$BASE" | grep -q "\[$milestone\].*: PASS"; done
OUT=$("$CH" lifecycle m11-ability-demo)
printf '%s\n' "$OUT"
for milestone in M11.4 M11.5 M11.6; do printf '%s\n' "$OUT" | grep -q "\[$milestone\].*: PASS"; done
printf '%s\n' "$OUT" | grep -q 'Duplicate declaration : rejected'
printf '%s\n' "$OUT" | grep -q 'Missing start binding : rejected safely'
printf '%s\n' "$OUT" | grep -q 'Final state           : STARTED'
printf '%s\n' "$OUT" | grep -q 'no ArkTS/ABC entry executed'
echo '[M11.4-M11.6] Ability lifecycle acceptance: PASS'
