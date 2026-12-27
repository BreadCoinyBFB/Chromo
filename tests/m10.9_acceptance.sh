#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
"$CH" api m10-inspect | grep -q 'async queue'
OUT=$("$CH" api m10-demo)
printf '%s\n' "$OUT"
for milestone in M10.1 M10.2 M10.3 M10.4 M10.5 M10.6 M10.7 M10.8 M10.9; do
  printf '%s\n' "$OUT" | grep -q "\[$milestone\].*: PASS"
done
printf '%s\n' "$OUT" | grep -q 'Native demo result: 42'
printf '%s\n' "$OUT" | grep -q 'Service backend: deterministic in-process mock'
printf '%s\n' "$OUT" | grep -q 'Result          : PASS'
"$CH" api compatibility >/dev/null
echo '[M10.9] M10.1-M10.9 compatibility regression: PASS'
