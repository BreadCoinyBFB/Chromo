#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
LOG=$(mktemp); trap 'rm -f "$LOG"' EXIT
"$CH" runtime vm object-model-demo | tee "$LOG"
grep -q '\[M9.10\].*PASS' "$LOG"
echo '[M9.10] Instance method dispatch and receiver compatibility: PASS'
