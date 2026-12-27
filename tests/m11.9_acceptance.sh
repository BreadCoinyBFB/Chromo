#!/usr/bin/env bash
set -euo pipefail
CH=$(realpath "${1:?path to chromo}")
"$CH" --version | grep -q '0.13.12-m13.12'
INSPECT=$("$CH" lifecycle m11-inspect)
printf '%s\n' "$INSPECT"
printf '%s\n' "$INSPECT" | grep -q 'Lifecycle transitions: foreground, background, pause, resume, stop'
BASE=$("$CH" lifecycle m11-demo)
for milestone in M11.1 M11.2 M11.3; do printf '%s\n' "$BASE" | grep -q "\[$milestone\].*: PASS"; done
ABILITY=$("$CH" lifecycle m11-ability-demo)
for milestone in M11.4 M11.5 M11.6; do printf '%s\n' "$ABILITY" | grep -q "\[$milestone\].*: PASS"; done
TRANSITIONS=$("$CH" lifecycle m11-transition-demo)
printf '%s\n' "$TRANSITIONS"
for milestone in M11.7 M11.8 M11.9; do printf '%s\n' "$TRANSITIONS" | grep -q "\[$milestone\].*: PASS"; done
printf '%s\n' "$TRANSITIONS" | grep -q 'Invalid transitions  : rejected'
printf '%s\n' "$TRANSITIONS" | grep -q 'Final state          : STOPPED'
printf '%s\n' "$TRANSITIONS" | grep -q 'no HarmonyOS OS lifecycle callbacks'
echo '[M11.1-M11.9] Lifecycle acceptance: PASS'
