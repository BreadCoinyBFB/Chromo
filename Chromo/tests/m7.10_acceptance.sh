#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.10_acceptance.sh /path/to/chromo}")
"$CH" --version | grep -q '0.7.12-m7.12'
out=$("$CH" runtime vm string-demo)
printf '%s\n' "$out"
grep -q 'Strings & Constants Demo (M7.10)' <<<"$out"
grep -q 'UTF-8 string allocation : PASS' <<<"$out"
grep -q 'string equality         : PASS' <<<"$out"
grep -q 'invalid reference guard : PASS' <<<"$out"
grep -q 'malformed UTF-8 guard   : PASS' <<<"$out"
echo 'M7.10 strings acceptance: PASS'
echo 'Scope: VM-owned UTF-8 strings, stable string handles, retrieval, equality and resource limits.'
echo 'ABC string-pool offset resolution, Ark MUTF-8 semantics, GC and full ArkTS string operations: NOT IMPLEMENTED.'
