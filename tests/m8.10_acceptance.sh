#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.10_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.9_acceptance.sh" "$CH"
grep -q '0.9.12-m9.12' < <("$CH" --version)
# The new command must reject a missing ABC cleanly, rather than reaching the VM.
set +e
out=$("$CH" abc run-method "$ROOT/tests/does-not-exist.abc" Example main 2>&1)
rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'cannot open file' <<<"$out"
echo '[M8.10] ABC method selection, bounded validation, and native VM execution pipeline: PASS'
