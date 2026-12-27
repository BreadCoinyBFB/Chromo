#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.7_acceptance.sh /path/to/chromo}")
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TMP="$ROOT/build-m7.7/fixtures"
mkdir -p "$TMP"
"$CH" --version | grep -q '0.7.12-m7.12'
python3 - "$TMP" <<'PY'
import pathlib, struct, sys
root=pathlib.Path(sys.argv[1])
def abc(name, code):
    h=bytearray(60); h[:5]=b'PANDA'; h[4:8]=bytes([12,0,6,0]); struct.pack_into('<I',h,8,60+len(code)); (root/name).write_bytes(h+code)
# ldai 0; jeqz +7 (skip ldai 99); ldai 99; return => 0
code=bytes([0x62])+struct.pack('<i',0)+bytes([0x4f,7])+bytes([0x62])+struct.pack('<i',99)+bytes([0x64])
abc('branch.abc',code)
# jmp 0 loops at its own instruction boundary until the step budget is exhausted
abc('loop.abc',bytes([0x4d,0,0x64]))
# jmp +1 targets the second byte of its own instruction (not an instruction boundary)
abc('bad-target.abc',bytes([0x4d,1,0x64]))
PY
out=$("$CH" runtime vm run "$TMP/branch.abc" 60 13 1 32)
printf '%s\n' "$out"
grep -q 'Execution             : PASS' <<<"$out"
grep -q 'Result value          : 0' <<<"$out"
if "$CH" runtime vm run "$TMP/loop.abc" 60 3 0 5 >"$TMP/loop.out" 2>&1; then echo 'expected loop step-budget rejection' >&2; exit 1; fi
grep -q 'RESOURCE_LIMIT' "$TMP/loop.out"
if "$CH" abc validate "$TMP/bad-target.abc" 60 3 0 >"$TMP/bad-target.out" 2>&1; then echo 'expected invalid branch target rejection' >&2; exit 1; fi
grep -q 'not an instruction boundary' "$TMP/bad-target.out"
echo 'M7.7 control-flow acceptance: PASS'
echo 'M7.7 scope: bounded relative jumps, zero/non-zero conditional branches, and step-limited loops.'
