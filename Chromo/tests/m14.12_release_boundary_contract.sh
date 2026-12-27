#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TRACKER="$ROOT/docs/M14.9-M14.12-RELEASE-TRACKER.md"
for milestone in M14.9 M14.10 M14.11 M14.12; do
  grep -Fq "$milestone" "$TRACKER"
done
grep -Fq 'original `Calc_Demo.hap`' "$TRACKER"
grep -Fq 'resource preview' "$TRACKER"
grep -Fq 'HAP callback functions' "$TRACKER"
grep -Fq 'framebuffer update' "$TRACKER"
grep -Fq 'does not claim M14.9, M14.10, M14.11, M14.12' "$TRACKER"
echo '[M14.12] release scope and no-false-acceptance contract: PASS'
