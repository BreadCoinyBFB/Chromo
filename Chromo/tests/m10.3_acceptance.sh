#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
"$CH" api m10-inspect | grep -q 'Execution     : not enabled'
OUT=$("$CH" api m10-demo)
printf '%s\n' "$OUT"
printf '%s\n' "$OUT" | grep -q '\[M10.1\].*: PASS'
printf '%s\n' "$OUT" | grep -q '\[M10.2\].*: PASS'
printf '%s\n' "$OUT" | grep -q '\[M10.3\].*: PASS'
printf '%s\n' "$OUT" | grep -q 'Result          : PASS'
"$CH" api compatibility >/dev/null
echo '[M10.3] M10.1-M10.3 acceptance: PASS'
