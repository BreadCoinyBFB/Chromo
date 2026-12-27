#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?usage: m7.9_acceptance.sh /path/to/chromo}")
"$CH" --version | grep -q '0.7.12-m7.12'
out=$("$CH" runtime vm data-demo)
printf '%s\n' "$out"
grep -q 'Runtime Data Model Demo (M7.9)' <<<"$out"
grep -q 'object allocation : PASS' <<<"$out"
grep -q 'property read     : PASS (score=42)' <<<"$out"
grep -q 'array allocation  : PASS' <<<"$out"
grep -q 'object reference  : PASS (identity preserved)' <<<"$out"
grep -q 'missing property  : PASS (undefined)' <<<"$out"
grep -q 'bounds guard      : PASS' <<<"$out"
echo 'M7.9 runtime data model acceptance: PASS'
echo 'Scope: bounded heap, tagged object references, named properties, arrays, identity and bounds checks.'
echo 'Strings, GC, prototypes, descriptors and production Ark object layout: NOT IMPLEMENTED.'
