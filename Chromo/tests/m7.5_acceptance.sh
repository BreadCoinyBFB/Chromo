#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.5_acceptance.sh /path/to/chromo}")
"$CH" --version | grep -q '0.7.12-m7.12'
"$CH" runtime vm inspect | grep -q 'Chromo Ark Virtual Machine Core (M7.5)'
out=$("$CH" runtime vm demo)
printf '%s\n' "$out"
grep -q 'initialize    : PASS (READY)' <<<"$out"
grep -q 'register I/O  : PASS (v2=42)' <<<"$out"
grep -q 'bounds guard  : PASS' <<<"$out"
grep -q 'step budget   : PASS (1/1000000; accounting only)' <<<"$out"
grep -q 'halt          : PASS (HALTED)' <<<"$out"
grep -q 'opcode execution: NOT IMPLEMENTED (M7.6+)' <<<"$out"
echo 'M7.5 VM core acceptance: PASS'
echo 'M7.5 acceptance scope: VM lifecycle, bounded frame allocation, register storage, accumulator, and step accounting only.'
echo 'Bytecode execution: NOT IMPLEMENTED.'
