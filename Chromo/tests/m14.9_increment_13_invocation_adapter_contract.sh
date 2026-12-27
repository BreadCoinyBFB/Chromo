#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/chromo/runtime/ark_lifecycle_invoker.cpp"
HDR="$ROOT/include/chromo/ark_lifecycle_invoker.h"
CMAKE="$ROOT/CMakeLists.txt"
grep -Fq 'FunctionRef> function = callable' "$SRC"
grep -Fq 'function->Call(' "$SRC"
grep -Fq 'arguments.data()' "$SRC"
grep -Fq 'arguments.size()' "$SRC"
grep -Fq 'tryCatch.HasCaught()' "$SRC"
grep -Fq 'invokeCallableLifecycle' "$HDR"
grep -Fq 'not manufacture AbilityContext objects' "$HDR"
grep -Fq 'chromo/runtime/ark_lifecycle_invoker.cpp' "$CMAKE"
if grep -Eq 'AbilityContext::New|WindowStage::New|JSValueRef::Undefined\(vm\).*Call' "$SRC"; then
  echo '[M14.9-I13] FAIL: synthetic framework arguments detected' >&2
  exit 1
fi
echo '[M14.9-I13] explicit-receiver/argument lifecycle invocation adapter contract: PASS'
