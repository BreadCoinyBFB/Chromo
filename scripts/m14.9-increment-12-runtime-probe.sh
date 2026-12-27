#!/usr/bin/env bash
# M14.9 Increment 12: run the first real Ark export/callable probe against Calc_Demo.hap.
# This is deliberately a probe, not Ability launch acceptance.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="${CHROMO_BIN:-$ROOT/build/chromo}"
HAP="${1:-${CHROMO_HAP_FIXTURE:-}}"
ABC_MEMBER="${CHROMO_ABC_MEMBER:-entry/ets/modules.abc}"
EXPORT_KEY="${CHROMO_ABILITY_EXPORT_KEY:-MainAbility}"
LIFECYCLE_METHOD="${CHROMO_LIFECYCLE_METHOD:-onCreate}"

if [[ -z "$HAP" ]]; then
  echo "Usage: $0 /path/to/Calc_Demo.hap" >&2
  echo "Optional: CHROMO_BIN, CHROMO_ABC_MEMBER, CHROMO_ABILITY_EXPORT_KEY, CHROMO_LIFECYCLE_METHOD" >&2
  exit 64
fi
if [[ ! -f "$HAP" ]]; then
  echo "[M14.9-I12] FAIL: HAP file not found: $HAP" >&2
  exit 66
fi
if [[ ! -x "$CH" ]]; then
  echo "[M14.9-I12] BLOCKED: Chromo executable not found/executable: $CH" >&2
  echo "Build Chromo with CHROMO_BUILD_ARK=ON using the pinned OpenHarmony sources first." >&2
  exit 4
fi

# Do not let a source checkout drift silently between pinning and runtime tests.
set +e
bash "$ROOT/scripts/verify-pinned-ark-sources.sh"
PIN_RC=$?
set -e
if [[ $PIN_RC -ne 0 ]]; then
  echo "[M14.9-I12] BLOCKED: pinned source identity gate returned $PIN_RC (0 required)." >&2
  exit 4
fi

printf '[M14.9-I12] HAP: %s\n' "$HAP"
printf '[M14.9-I12] ABC member: %s\n' "$ABC_MEMBER"
printf '[M14.9-I12] export key hypothesis: %s\n' "$EXPORT_KEY"
printf '[M14.9-I12] lifecycle property: %s\n' "$LIFECYCLE_METHOD"

set +e
OUTPUT="$("$CH" hap ark-export "$HAP" "$ABC_MEMBER" "$EXPORT_KEY" "$LIFECYCLE_METHOD" 2>&1)"
RC=$?
set -e
printf '%s\n' "$OUTPUT"

if [[ $RC -eq 4 ]] || grep -Fq 'Embedded Ark available: NO' <<<"$OUTPUT"; then
  echo '[M14.9-I12] BLOCKED: this Chromo binary does not contain the embedded Ark runtime.' >&2
  exit 4
fi
if [[ $RC -ne 0 ]] || ! grep -Fq 'ABC module executed: YES' <<<"$OUTPUT"; then
  echo "[M14.9-I12] BLOCKED: Ark did not execute the requested module (exit $RC)." >&2
  exit 5
fi
if ! grep -Fq 'Requested export resolved: YES' <<<"$OUTPUT"; then
  echo '[M14.9-I12] INCOMPLETE: module executed, but the supplied export key was not resolved.' >&2
  echo '[M14.9-I12] Do not guess another key; inspect the real module export metadata first.' >&2
  exit 6
fi
if ! grep -Fq 'Lifecycle property callable: YES' <<<"$OUTPUT"; then
  echo '[M14.9-I12] INCOMPLETE: export resolved, but the requested lifecycle property is not callable.' >&2
  exit 7
fi

echo '[M14.9-I12] PASS: real Ark module execution, export resolution, and lifecycle callable lookup verified.'
echo '[M14.9-I12] Scope: no lifecycle callback invocation, Ability framework bootstrap, ArkUI rendering, or VNC callback routing is claimed.'
