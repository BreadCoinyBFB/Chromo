#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
"$CH" api m10-inspect | grep -q 'metadata catalog'
OUT=$("$CH" api m10-demo)
printf '%s\n' "$OUT"
for milestone in M10.1 M10.2 M10.3 M10.4 M10.5 M10.6 M10.7 M10.8 M10.9 M10.10 M10.11 M10.12; do
  printf '%s\n' "$OUT" | grep -q "\[$milestone\].*: PASS"
done
printf '%s\n' "$OUT" | grep -q 'Native demo result: 42'
printf '%s\n' "$OUT" | grep -q 'HAP scope: package metadata and ABC inventory only'
printf '%s\n' "$OUT" | grep -q 'Result          : PASS'
if "$CH" api m10-hap /path/that/does/not/exist.hap >/dev/null 2>&1; then
  echo '[M10.11] invalid HAP path was unexpectedly accepted' >&2
  exit 1
fi
"$CH" api compatibility >/dev/null
echo '[M10.12] M10.1-M10.12 acceptance: PASS'
