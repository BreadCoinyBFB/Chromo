#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m9.3_acceptance.sh /path/to/chromo}")"
"$CH" --version | grep -q '0.13.12-m13.12'
"$CH" runtime vm object-model-demo | tee /tmp/chromo-m9-demo-$$.log
LOG="/tmp/chromo-m9-demo-$$.log"
trap 'rm -f "$LOG"' EXIT
grep -q '\[M9.1\].*PASS' "$LOG"
grep -q '\[M9.2\].*PASS' "$LOG"
grep -q '\[M9.3\].*PASS' "$LOG"
echo '[M9.1-M9.3] Combined object/class/instance acceptance: PASS'
