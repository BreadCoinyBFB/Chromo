#!/usr/bin/env bash
# M14.9 Increment 14: inspect all six lifecycle properties against one real HAP.
# This is a fail-closed probe; it does not invoke lifecycle callbacks.
set -uo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${CHROMO_BIN:-$ROOT/build/chromo}"
HAP="${1:-${CHROMO_HAP_FIXTURE:-}}"
ABC_MEMBER="${CHROMO_ABC_MEMBER:-entry/ets/modules.abc}"
EXPORT_KEY="${CHROMO_ABILITY_EXPORT_KEY:-MainAbility}"
REPORT="${CHROMO_LIFECYCLE_REPORT:-$ROOT/build/m14.9-lifecycle-surface.tsv}"
METHODS=(onCreate onDestroy onBackground onForeground onWindowStageCreate onWindowStageDestroy)
if [[ -z "$HAP" ]]; then echo "Usage: $0 /path/to/Calc_Demo.hap" >&2; exit 64; fi
if [[ ! -f "$HAP" ]]; then echo "[M14.9-I14] FAIL: HAP not found: $HAP" >&2; exit 66; fi
if [[ ! -x "$CH" ]]; then echo "[M14.9-I14] BLOCKED: executable unavailable: $CH" >&2; exit 4; fi
if ! bash "$ROOT/scripts/verify-pinned-ark-sources.sh"; then
  echo '[M14.9-I14] BLOCKED: exact pinned Ark source identity not verified' >&2; exit 4
fi
mkdir -p "$(dirname "$REPORT")"
printf 'method\tmodule_executed\texport_resolved\tcallable\texit_code\n' > "$REPORT"
passed=0; failed=0; blocked=0
for method in "${METHODS[@]}"; do
  echo "[M14.9-I14] probing $method"
  output=$("$CH" hap ark-export "$HAP" "$ABC_MEMBER" "$EXPORT_KEY" "$method" 2>&1)
  rc=$?
  printf '%s\n' "$output"
  module=NO; export=NO; callable=NO
  grep -Fq 'ABC module executed: YES' <<<"$output" && module=YES
  grep -Fq 'Requested export resolved: YES' <<<"$output" && export=YES
  grep -Fq 'Lifecycle property callable: YES' <<<"$output" && callable=YES
  printf '%s\t%s\t%s\t%s\t%s\n' "$method" "$module" "$export" "$callable" "$rc" >> "$REPORT"
  if [[ $rc -eq 4 ]] || grep -Fq 'Embedded Ark available: NO' <<<"$output"; then
    blocked=$((blocked+1)); echo "[M14.9-I14] BLOCKED: $method (Ark unavailable)" >&2
  elif [[ $module == YES && $export == YES && $callable == YES && $rc -eq 0 ]]; then
    passed=$((passed+1)); echo "[M14.9-I14] PASS: $method is callable"
  else
    failed=$((failed+1)); echo "[M14.9-I14] INCOMPLETE: $method (see report)" >&2
  fi
done
echo "[M14.9-I14] summary: callable=$passed incomplete=$failed blocked=$blocked"
echo "[M14.9-I14] report: $REPORT"
echo '[M14.9-I14] scope: property lookup only; no lifecycle callback invocation or Ability launch.'
if [[ $blocked -gt 0 ]]; then exit 4; fi
if [[ $failed -gt 0 ]]; then exit 7; fi
exit 0
