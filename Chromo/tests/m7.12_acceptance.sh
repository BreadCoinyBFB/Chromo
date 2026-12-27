#!/usr/bin/env bash
# Chromo M7.12 consolidated Ark runtime foundations acceptance.
# Usage: tests/m7.12_acceptance.sh /path/to/chromo
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m7.12_acceptance.sh /path/to/chromo}")"
[ -x "$CH" ] || { echo "error: binary is not executable: $CH" >&2; exit 2; }
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

"$CH" --version | grep -q '0.7.12-m7.12'
echo '[M7.12] Version identity: PASS'

# One complete regression run, then each milestone's focused acceptance.
"$ROOT/tests/run_tests.sh" "$CH" | tee "$TMP/regression.log"
grep -q 'failed=0' "$TMP/regression.log"
echo '[M7.12] Core regression suite: PASS'

# Architecture and ABC discovery/decoder/validator are covered by the core regression suite.
"$CH" runtime inspect >"$TMP/runtime-inspect.log"
grep -q 'Chromo Ark Runtime Architecture' "$TMP/runtime-inspect.log"
echo '[M7.12] M7.1 runtime architecture: PASS'
echo '[M7.12] M7.2–M7.4 ABC discovery/decoder/validator regression coverage: PASS'

# Run the focused acceptance scripts that do not repeat the entire core suite.
for milestone in 8 9 10 11; do
  script="$ROOT/tests/m7.${milestone}_acceptance.sh"
  [ -x "$script" ] || chmod +x "$script"
  echo "[M7.12] Rechecking M7.${milestone} focused acceptance"
  "$script" "$CH" >"$TMP/m7.${milestone}.log" 2>&1 || {
    cat "$TMP/m7.${milestone}.log"
    echo "M7.12: FAIL (M7.${milestone} acceptance)" >&2
    exit 1
  }
  grep -q 'PASS' "$TMP/m7.${milestone}.log"
  echo "[M7.12] M7.${milestone}: PASS"
done

# Verify final integration explicitly and preserve the synthetic-execution boundary.
out=$("$CH" runtime vm integration-demo)
printf '%s\n' "$out"
grep -q 'integration status    : PASS' <<<"$out"
grep -q 'HAP method execution  : NOT CLAIMED' <<<"$out"

echo 'M7.12 consolidated acceptance: PASS'
echo 'M7 runtime foundations: ACCEPTED (bounded supported-subset execution; synthetic fixtures).'
echo 'Actual applications.hap method execution: NOT YET VERIFIED.'
echo 'ArkTS language/API completeness, GC, exceptions, full calling convention and full app compatibility: OUT OF SCOPE.'
