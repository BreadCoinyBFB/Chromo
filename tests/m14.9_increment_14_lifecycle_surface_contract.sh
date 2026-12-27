#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SCRIPT="$ROOT/scripts/m14.9-increment-14-lifecycle-surface-probe.sh"
bash -n "$SCRIPT"
for method in onCreate onDestroy onBackground onForeground onWindowStageCreate onWindowStageDestroy; do
  grep -Fq "$method" "$SCRIPT"
done
grep -Fq 'hap ark-export' "$SCRIPT"
grep -Fq 'verify-pinned-ark-sources.sh' "$SCRIPT"
grep -Fq 'Lifecycle property callable: YES' "$SCRIPT"
grep -Fq 'no lifecycle callback invocation or Ability launch' "$SCRIPT"
if grep -Eq 'FunctionRef::Call|->Call\(' "$SCRIPT"; then
  echo '[M14.9-I14] FAIL: probe must inspect, not invoke callbacks' >&2; exit 1
fi
echo '[M14.9-I14] six-method lifecycle surface probe contract: PASS'
