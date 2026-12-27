#!/usr/bin/env bash
# Regression for compiler-generated Ark method identities ending in '#'.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${1:-${CHROMO_BIN:-$ROOT/build/chromo}}"
ABC="${CHROMO_ABC_FIXTURE:-$ROOT/modules.abc}"
CLASS='Lohos.samples.distributedcalc/entry/ets/MainAbility/MainAbility;'
[[ -x "$CH" && -f "$ABC" ]] || { echo 'missing Chromo executable or API-12 ABC fixture' >&2; exit 2; }
OUT=$("$CH" abc ability-plan "$ABC" "$CLASS")
grep -Fq '#~@0>@1*#' <<<"$OUT" || { printf '%s\n' "$OUT" >&2; echo 'trailing-delimiter internal method identity was lost' >&2; exit 1; }
if grep -Eq '^  *$' <<<"$OUT"; then
  printf '%s\n' "$OUT" >&2
  echo 'ability plan contains a blank method label' >&2
  exit 1
fi
echo '[M14.9] compiler-generated method identity preservation: PASS'
