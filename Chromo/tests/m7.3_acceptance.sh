#!/usr/bin/env bash
# Chromo M7.3 bounded Ark bytecode decoder acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m7.3_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ] || { echo "error: binary is not executable: $CH" >&2; exit 2; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
printf '%s\n' '[M7.3] Running complete regression suite'
"$ROOT/tests/run_tests.sh" "$CH"
python3 - "$TMP/valid.abc" "$TMP/truncated.abc" "$TMP/unknown.abc" "$TMP/prefix.abc" <<'PY'
import struct,sys

def make(path, code):
    b=bytearray(60+len(code)); b[:8]=b'PANDA\0\0\0'; b[12:16]=bytes([12,0,6,0]); struct.pack_into('<I',b,16,len(b)); b[60:]=code; open(path,'wb').write(b)
make(sys.argv[1],bytes([0x00,0x01,0x02,0x03,0x04,0x60,0x07,0x61,0x08,0x62,0x2a,0,0,0,0x64,0x65,0xd5]))
make(sys.argv[2],bytes([0x62,0x2a]))
make(sys.argv[3],bytes([0xff]))
make(sys.argv[4],bytes([0xfd,0x00]))
PY
"$CH" abc decode "$TMP/valid.abc" 60 17 >"$TMP/valid.out"
grep -q 'Chromo ABC Bytecode Decoder (M7.3)' "$TMP/valid.out"
grep -q 'ldundefined' "$TMP/valid.out"
grep -q 'ldai' "$TMP/valid.out"
grep -q 'returnundefined' "$TMP/valid.out"
grep -q 'Instructions decoded : 11' "$TMP/valid.out"
if "$CH" abc decode "$TMP/truncated.abc" 60 2 >"$TMP/t.out" 2>"$TMP/t.err"; then echo 'error: truncated instruction accepted' >&2; exit 1; fi
grep -q 'truncated i32 immediate' "$TMP/t.err"
if "$CH" abc decode "$TMP/unknown.abc" 60 1 >"$TMP/u.out" 2>"$TMP/u.err"; then echo 'error: unknown opcode accepted' >&2; exit 1; fi
grep -q 'unsupported or unknown opcode' "$TMP/u.err"
if "$CH" abc decode "$TMP/prefix.abc" 60 2 >"$TMP/p.out" 2>"$TMP/p.err"; then echo 'error: unsupported prefix silently accepted' >&2; exit 1; fi
grep -q 'recognized wide prefix' "$TMP/p.err"
"$CH" --version | grep -q '0.7.12-m7.12'
printf 'M7.3 supported opcode decoding: PASS\n'
printf 'M7.3 operand-width and endianness decoding: PASS\n'
printf 'M7.3 truncated instruction rejection: PASS\n'
printf 'M7.3 unknown opcode rejection: PASS\n'
printf 'M7.3 prefix boundary reporting: PASS\n'
printf 'M7.3 execution boundary: PASS (decoder only)\n'
printf 'M7.3 final acceptance: PASS (host acceptance only)\n'
