#!/usr/bin/env bash
# Diagnostic regression for the supplied Calc_Demo fixture. This is not an
# application-launch acceptance test; it ensures blockers are never reported PASS.
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
HAP=${2:?path to Calc_Demo.hap}
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
set +e
"$CH" hap m14-audit "$HAP" >"$T/report.txt" 2>&1
rc=$?
set -e
[[ $rc -ne 0 ]]
grep -q '\[M14.7\] HAP ABC inventory and VM opcode compatibility audit: BLOCKED' "$T/report.txt"
grep -q 'Decoded methods: 136' "$T/report.txt"
grep -q 'Rejected methods/modules: 147' "$T/report.txt"
grep -q 'Unsupported instructions: 1192' "$T/report.txt"
grep -q 'Result: BLOCKED' "$T/report.txt"
if grep -q 'Result: PASS' "$T/report.txt"; then
  echo 'ERROR: blocked HAP was incorrectly reported as PASS' >&2
  exit 1
fi
printf '[M14.7 diagnostic] ISA-backed decoder coverage regression: PASS (136/283 decoded)\n'
printf '[M14.7 diagnostic] real HAP blockers are reported as BLOCKED: PASS\n'
printf 'NOTE: this does not execute the original application or satisfy M14.7–M14.9.\n'
