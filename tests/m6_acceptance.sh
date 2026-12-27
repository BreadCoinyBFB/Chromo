#!/usr/bin/env bash
# Chromo M6.12 final release gate. Usage: tests/m6_acceptance.sh /path/to/chromo
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m6_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ] || { echo "error: binary is not executable: $CH" >&2; exit 2; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

printf '%s\n' '[M6.12] Running complete Chromo regression suite'
"$ROOT/tests/run_tests.sh" "$CH"

printf '%s\n' '[M6.12] Creating minimal real-format ABC header fixture'
python3 - "$TMP/empty.abc" <<'PY'
import struct, sys
# 60-byte Panda ABC header, version 12.0.6.0, no indexes or regions.
header = struct.pack('<8sI4B11I', b'PANDA\0\0\0', 0, 12, 0, 6, 0,
                     60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
assert len(header) == 60
open(sys.argv[1], 'wb').write(header)
PY

REPORT="$TMP/report.txt"
"$CH" abc report "$TMP/empty.abc" >"$REPORT"
grep -q 'Unified ABC Inspection Report (M6.12)' "$REPORT"
grep -q 'Cross-reference result  : PASS' "$REPORT"
grep -q 'Runtime compatibility   : NOT ESTABLISHED' "$REPORT"
grep -q 'Execution readiness     : NOT ESTABLISHED' "$REPORT"
"$CH" abc crossrefs "$TMP/empty.abc" >"$TMP/alias.txt"
grep -q 'Cross-reference result  : PASS' "$TMP/alias.txt"

printf 'M6.12 final acceptance: PASS\n'
printf 'Regression suite: PASS\n'
printf 'Unified report smoke test: PASS\n'
printf 'Legacy crossrefs alias: PASS\n'
printf 'Execution boundary: correctly reported as NOT ESTABLISHED\n'
printf 'M6 release status: ACCEPTED (host acceptance only)\n'
