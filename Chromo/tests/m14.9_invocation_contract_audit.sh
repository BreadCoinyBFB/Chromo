#!/usr/bin/env bash
# Static method-kind / receiver-requirement audit for the API-12 MainAbility fixture.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
ABC="${CHROMO_ABC_FIXTURE:-$ROOT/modules.abc}"
CLASS='Lohos.samples.distributedcalc/entry/ets/MainAbility/MainAbility;'
[[ -x "$CH" && -f "$ABC" ]] || { echo 'missing Chromo executable or API-12 ABC fixture' >&2; exit 2; }
OUT=$("$CH" abc ability-plan "$ABC" "$CLASS")
grep -Fq 'access flags      :' <<<"$OUT"
grep -Eq 'method kind       : (STATIC|INSTANCE)' <<<"$OUT"
grep -Eq 'receiver required : (YES \(instance method\)|NO \(static method\))' <<<"$OUT"
grep -Fq 'Invocation ABI audit : PASS (method kind and receiver requirement classified)' <<<"$OUT"
grep -Fq 'Receiver resolution  : NOT PERFORMED (metadata requirement only)' <<<"$OUT"
grep -Fq 'Argument construction: NOT PERFORMED' <<<"$OUT"
grep -Fq 'Invocation           : NOT PERFORMED' <<<"$OUT"
echo '[M14.9] invocation-contract metadata audit: PASS (no receiver or arguments fabricated)'
