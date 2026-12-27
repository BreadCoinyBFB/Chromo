#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.6_acceptance.sh /path/to/chromo}")
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TMP="$ROOT/build-m7.6/fixtures"
mkdir -p "$TMP"
"$CH" --version | grep -q '0.7.12-m7.12'
"$CH" runtime vm inspect | grep -q 'Primitive handlers'
out=$("$CH" runtime vm demo)
printf '%s\n' "$out"
grep -q 'result   : 12' <<<"$out"
grep -q 'state    : HALTED' <<<"$out"
python3 - "$TMP" <<'PY'
import pathlib, struct, sys
root=pathlib.Path(sys.argv[1])
def abc(name, code):
    h=bytearray(60); h[:5]=b'PANDA'; h[4:8]=bytes([12,0,6,0]); struct.pack_into('<I',h,8,60+len(code)); (root/name).write_bytes(h+code)
# ldai 7; sta v0; ldai 5; add2 RR,v0; return => 12
abc('add.abc', bytes([0x62])+struct.pack('<i',7)+bytes([0x61,0])+bytes([0x62])+struct.pack('<i',5)+bytes([0x0a,0,0])+bytes([0x64]))
# ldai 9; sta v0; ldai 0; div2 RR,v0; return => division-by-zero rejection
abc('divzero.abc', bytes([0x62])+struct.pack('<i',9)+bytes([0x61,0])+bytes([0x62])+struct.pack('<i',0)+bytes([0x0d,0,0])+bytes([0x64]))
# ldai 1; return
abc('step.abc', bytes([0x62])+struct.pack('<i',1)+bytes([0x64]))
PY
out=$("$CH" runtime vm run "$TMP/add.abc" 60 16 1)
printf '%s\n' "$out"
grep -q 'Execution             : PASS' <<<"$out"
grep -q 'Result value          : 12' <<<"$out"
if "$CH" runtime vm run "$TMP/divzero.abc" 60 16 1 >"$TMP/divzero.out" 2>&1; then echo 'expected division-by-zero rejection' >&2; exit 1; fi
grep -q 'DIVIDE_BY_ZERO' "$TMP/divzero.out"
if "$CH" runtime vm run "$TMP/step.abc" 60 6 0 1 >"$TMP/step.out" 2>&1; then echo 'expected step budget rejection' >&2; exit 1; fi
grep -q 'RESOURCE_LIMIT' "$TMP/step.out"
echo 'M7.6 primitive execution acceptance: PASS'
echo 'M7.6 scope: bounded linear integer/boolean primitive subset; no branches, objects, calls, strings, or general ArkTS execution.'
