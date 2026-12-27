#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/chromo/runtime/ark_embed.cpp"
HDR="$ROOT/include/chromo/ark_embed.h"
MAIN="$ROOT/chromo/core/main.cpp"
grep -q 'GetExportObjectFromOhmUrl(vm, ohmUrl, exportKey)' "$SRC"
grep -q 'exported->Get(vm, lifecycleMethod.c_str())' "$SRC"
grep -q 'candidate->IsFunction(vm)' "$SRC"
grep -q 'bool exportResolved = false' "$HDR"
grep -q 'bool lifecycleCallable = false' "$HDR"
grep -q 'std::string(argv\[2\]) == "ark-export"' "$MAIN"
if grep -q 'FunctionRef.*Call\|->Call(vm' "$SRC"; then
  echo '[M14.9] FAIL: export inspection must not invoke lifecycle callbacks without framework arguments' >&2
  exit 1
fi
echo '[M14.9] export-key lookup and lifecycle callable inspection wiring: PASS'
echo '[M14.9] lifecycle callback invocation intentionally not performed'
