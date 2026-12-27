#!/usr/bin/env bash
# Real-engine proof: assemble a bytecode fixture with OpenHarmony pandasm, then execute it via Chromo's Ark host.
# Usage: tests/m14.7_engine_acceptance.sh <build-dir>
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BUILD=$(realpath "${1:?usage: tests/m14.7_engine_acceptance.sh <build-dir>}")
for bin in chromo ark_js_vm pandasm; do
  [ -x "$BUILD/$bin" ] || { echo "missing real-engine build artifact: $BUILD/$bin" >&2; exit 2; }
done
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT

"$BUILD/pandasm" "$ROOT/tests/bytecode/hello.pa" "$T/hello.abc" >/dev/null
[ -s "$T/hello.abc" ] || { echo 'pandasm produced no ABC file' >&2; exit 3; }

# Force the exact engine under test; do not accept PATH fallback or any Chromo-internal interpreter.
set +e
OUT=$(CHROMO_ARK_VM="$BUILD/ark_js_vm" "$BUILD/chromo" runtime ark run "$T/hello.abc" 2>"$T/stderr")
RC=$?
set -e
if [ "$RC" -ne 0 ]; then
  cat "$T/stderr" >&2
  echo "real Ark execution failed (exit=$RC)" >&2
  exit 4
fi
if [ "$OUT" != 'hello from ark bytecode' ]; then
  printf 'unexpected Ark output:\n%s\n' "$OUT" >&2
  cat "$T/stderr" >&2
  exit 5
fi
grep -q 'state=COMPLETED; exit=0' "$T/stderr" || {
  cat "$T/stderr" >&2
  echo 'Chromo did not report a completed real-engine execution' >&2
  exit 6
}

echo '[M14.7] OpenHarmony pandasm generated a real ABC module: PASS'
echo '[M14.7] Chromo launched the AArch64 OpenHarmony ark_js_vm: PASS'
echo '[M14.7] Ark bytecode executed and produced exact expected output: PASS'
echo '[M14.7] Chromo reported COMPLETED with exit status 0: PASS'
