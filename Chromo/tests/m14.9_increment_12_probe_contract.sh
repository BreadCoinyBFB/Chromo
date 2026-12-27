#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SCRIPT="$ROOT/scripts/m14.9-increment-12-runtime-probe.sh"
bash -n "$SCRIPT"
grep -Fq 'hap ark-export' "$SCRIPT"
grep -Fq 'Requested export resolved: YES' "$SCRIPT"
grep -Fq 'Lifecycle property callable: YES' "$SCRIPT"
grep -Fq 'verify-pinned-ark-sources.sh' "$SCRIPT"
if grep -Eq 'FunctionRef::Call|->Call\(' "$SCRIPT"; then
  echo '[M14.9-I12] FAIL: probe script must not invoke lifecycle callbacks' >&2
  exit 1
fi
echo '[M14.9-I12] runtime probe gate syntax and fail-closed contract: PASS'
