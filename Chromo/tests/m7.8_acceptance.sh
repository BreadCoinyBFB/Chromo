#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.8_acceptance.sh /path/to/chromo}")
"$CH" --version | grep -q '0.7.12-m7.12'
inspect=$("$CH" runtime vm inspect)
printf '%s\n' "$inspect"
grep -q 'Method invocation' <<<"$inspect"
out=$("$CH" runtime vm invoke-demo)
printf '%s\n' "$out"
grep -q 'Method Invocation Demo (M7.8)' <<<"$out"
grep -q 'arguments  : 1 (v2=7)' <<<"$out"
grep -q 'result     : 12' <<<"$out"
grep -q 'state      : HALTED' <<<"$out"
echo 'M7.8 method invocation acceptance: PASS'
echo 'M7.8 scope: explicit method descriptor, bounded frame allocation, argument marshalling, return propagation.'
echo 'Ark call opcodes and Ark FunctionObject/NewTarget/this ABI: NOT IMPLEMENTED.'
