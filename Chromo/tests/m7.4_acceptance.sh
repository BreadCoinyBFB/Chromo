#!/usr/bin/env bash
# M7.4 bounded bytecode validation acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m7.4_acceptance.sh /path/to/chromo}")"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
"$ROOT/tests/run_tests.sh" "$CH" >"$TMP/regression.log"
grep -q 'failed=0' "$TMP/regression.log"
python3 - "$TMP/valid.abc" "$TMP/badreg.abc" "$TMP/truncated.abc" "$TMP/empty.abc" <<'PY'
import struct,sys

def make(path, code):
    b=bytearray(60+len(code)); b[:8]=b'PANDA\0\0\0'; b[12:16]=bytes([12,0,6,0]); struct.pack_into('<I',b,16,len(b)); b[60:]=code; open(path,'wb').write(b)
make(sys.argv[1],bytes([0x60,0x02,0x61,0x03,0x44,0x21,0x45,0x01,0x02,0x64]))
make(sys.argv[2],bytes([0x60,0x04,0x64]))
make(sys.argv[3],bytes([0x62,0x2a]))
make(sys.argv[4],b'')
PY
"$CH" abc validate "$TMP/valid.abc" 60 10 4 >"$TMP/valid.out"
grep -q 'Instruction boundaries: PASS' "$TMP/valid.out"
grep -q 'Register bounds      : PASS' "$TMP/valid.out"
grep -q 'Branch targets       : NOT CHECKED' "$TMP/valid.out"
if "$CH" abc validate "$TMP/badreg.abc" 60 3 4 >"$TMP/bad.out" 2>"$TMP/bad.err"; then echo 'error: out-of-range register accepted' >&2; exit 1; fi
grep -q 'outside num_vregs=4' "$TMP/bad.err"
if "$CH" abc validate "$TMP/truncated.abc" 60 2 4 >"$TMP/trunc.out" 2>"$TMP/trunc.err"; then echo 'error: truncated instruction accepted' >&2; exit 1; fi
grep -q 'truncated i32 immediate' "$TMP/trunc.err"
if "$CH" abc validate "$TMP/empty.abc" 60 0 4 >"$TMP/empty.out" 2>"$TMP/empty.err"; then echo 'error: empty method accepted' >&2; exit 1; fi
grep -q 'code_size must be greater than zero' "$TMP/empty.err"
"$CH" --version | grep -q '0.7.12-m7.12'
echo 'M7.4 instruction boundary validation: PASS'
echo 'M7.4 register bounds validation: PASS'
echo 'M7.4 truncated instruction rejection: PASS'
echo 'M7.4 empty method rejection: PASS'
echo 'M7.4 unsupported branch boundary: PASS (explicitly not checked)'
echo 'M7.4 final acceptance: PASS (host acceptance only)'
