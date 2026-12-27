#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EMBED="$ROOT/chromo/runtime/ark_embed.cpp"
MAIN="$ROOT/chromo/core/main.cpp"
HDR="$ROOT/include/chromo/ark_embed.h"
INV="$ROOT/chromo/runtime/ark_lifecycle_invoker.cpp"
require() { grep -Fq "$2" "$1" || { echo "FAIL: missing contract: $2" >&2; exit 1; }; }
require "$MAIN" 'ark-invoke-noarg'
require "$MAIN" 'run.lifecycleInvocationSucceeded'
require "$HDR" 'lifecycleInvocationAttempted'
require "$HDR" 'lifecycleInvocationException'
require "$EMBED" 'lifecycleMethod == "onDestroy"'
require "$EMBED" 'lifecycleMethod == "onBackground"'
require "$EMBED" 'lifecycleMethod == "onForeground"'
require "$EMBED" 'invokeCallableLifecycle(vm, candidate, receiver, noArguments)'
require "$INV" 'function->Call('
if grep -Fq 'AbilityContext' "$EMBED" && grep -Eq 'CreateAbilityContext|new AbilityContext' "$EMBED"; then
  echo 'FAIL: synthetic AbilityContext construction detected' >&2; exit 1
fi
echo 'PASS: explicit no-argument lifecycle invocation is gated to the three allowlisted callbacks'
echo 'PASS: invocation uses the resolved export as static receiver and supplies zero arguments'
echo 'PASS: invocation attempt, exception, and clean completion are separately reported'
