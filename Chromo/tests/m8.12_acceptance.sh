#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CH="$(realpath "${1:?usage: tests/m8.12_acceptance.sh /path/to/chromo}")"
"$ROOT/tests/m8.11_acceptance.sh" "$CH"
"$CH" --version | grep -q '0.9.12-m9.12'
# Final gate: all exposed M8 runtime entry points must remain discoverable.
set +e
USAGE=$("$CH" 2>&1)
set -e
grep -q 'abc run-method' <<<"$USAGE"
grep -q 'hap run-method' <<<"$USAGE"
# HAP command must reject malformed input deterministically.
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
printf 'not a zip archive\n' > "$TMP/bad.hap"
set +e
OUT=$("$CH" hap run-method "$TMP/bad.hap" classes.abc Example main 2>&1)
RC=$?
set -e
[[ $RC -ne 0 ]]
grep -Eqi 'cannot load HAP|invalid|zip' <<<"$OUT"
echo '[M8.12] Final M8 runtime acceptance gate: PASS'
echo '[M8.12] Scope: bounded ABC/HAP method execution only; full HarmonyOS application compatibility NOT established.'
