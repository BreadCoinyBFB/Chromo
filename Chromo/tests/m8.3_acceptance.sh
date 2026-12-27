#!/usr/bin/env bash
# M8.3 comparison and combined M8.2/M8.3 acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.3_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.2_acceptance.sh" "$CH"
out=$("$CH" runtime vm comparison-demo); printf '%s\n' "$out"
grep -q 'M8.3 comparison execution           : PASS' <<<"$out"
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
python3 - "$TMP/compare.abc" <<'PY'
import sys
# istrue, isfalse, strictnoteq RR,v0, return
open(sys.argv[1],'wb').write(bytes(60)+bytes([0x23,0x24,0x27,0,0,0x64]))
PY
out=$("$CH" abc decode "$TMP/compare.abc" 60 6); printf '%s\n' "$out"
for op in istrue isfalse strictnoteq; do grep -q "$op" <<<"$out"; done
echo '[M8.3] Comparison decoder acceptance: PASS'
echo '[M8.3] Combined M8.2 + M8.3 acceptance: PASS'
