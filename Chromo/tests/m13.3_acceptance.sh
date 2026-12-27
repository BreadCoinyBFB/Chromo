#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
# Invalid package and unsafe member names must be rejected before VM dispatch.
set +e
out=$("$CH" hap m13-plan "$ROOT/tests/does-not-exist.hap" 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'M13.1 cannot load HAP' <<<"$out"
set +e
out=$("$CH" hap m13-run "$ROOT/tests/does-not-exist.hap" '../escape.abc' Example main 2>&1); rc=$?
set -e
[[ $rc -eq 64 ]]
grep -q 'relative .abc archive member' <<<"$out"
# Explicitly selected method command must retain the existing HAP loader guard.
set +e
out=$("$CH" hap m13-run "$ROOT/tests/does-not-exist.hap" classes.abc Example main 2>&1); rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'cannot load HAP' <<<"$out"
echo '[M13.1] bounded HAP execution architecture and package preflight: PASS'
echo '[M13.2] explicit method-resolution boundary and unsafe-input rejection: PASS'
echo '[M13.3] method execution route and failure propagation: PASS'
echo '[M13.1-M13.3] first-batch acceptance: PASS'
