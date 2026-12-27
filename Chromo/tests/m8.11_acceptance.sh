#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.11_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.10_acceptance.sh" "$CH"
grep -q '0.9.12-m9.12' < <("$CH" --version)
set +e
out=$("$CH" hap run-method "$ROOT/tests/does-not-exist.hap" classes.abc Example main 2>&1)
rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q 'cannot load HAP' <<<"$out"
set +e
out=$("$CH" hap run-method "$ROOT/tests/does-not-exist.hap" ../escape.abc Example main 2>&1)
rc=$?
set -e
[[ $rc -eq 64 ]]
grep -q 'relative .abc archive path' <<<"$out"
echo '[M8.11] HAP package binding, embedded ABC selection, and bounded method dispatch: PASS'
