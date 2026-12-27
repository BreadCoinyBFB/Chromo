#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.11_acceptance.sh /path/to/chromo}")
"$CH" --version | grep -q '0.7.12-m7.12'
out=$("$CH" runtime vm integration-demo)
printf '%s\n' "$out"
grep -q 'Ark runtime/context   : PASS' <<<"$out"
grep -q 'string/object/array   : PASS (applications.hap)' <<<"$out"
grep -q 'bounded VM execution  : PASS (result=19' <<<"$out"
grep -q 'integration status    : PASS' <<<"$out"
grep -q 'HAP method execution  : NOT CLAIMED' <<<"$out"
echo 'M7.11 runtime integration acceptance: PASS'
echo 'Scope: runtime context + VM + heap values + bounded synthetic execution; no actual HAP method execution claimed.'
