#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.5_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.4_acceptance.sh" "$CH"
out=$("$CH" runtime vm call-demo); printf '%s\n' "$out"
grep -q 'M8.5 bounded internal call demo     : PASS' <<<"$out"
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
python3 - "$TMP/calls.abc" <<'PY'
import sys
# definefunc: reserved16, method16, argc8; callarg0 reserved8; callarg1 reserved8 + v8; callrange reserved8,count8,first8
code=bytes([0x74,0,0,7,0,1, 0x29,0, 0x2a,0,3, 0x73,0,2,4])
open(sys.argv[1],'wb').write(bytes(60)+code)
PY
out=$("$CH" abc decode "$TMP/calls.abc" 60 15); printf '%s\n' "$out"
for op in definefunc callarg0 callarg1 callrange; do grep -q "$op" <<<"$out"; done
echo '[M8.5] call instruction decoder acceptance: PASS'
echo '[M8.5] Combined M8.1-M8.5 acceptance: PASS'
