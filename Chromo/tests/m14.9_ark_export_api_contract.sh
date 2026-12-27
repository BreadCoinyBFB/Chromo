#!/usr/bin/env bash
# Checks the exact public Ark JSNApi surface needed for module export lookup
# and function invocation. This does not execute Ark or a HAP callback.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
EXPO="$ROOT/third_party/arkcompiler_ets_runtime/ecmascript/napi/include/jsnapi_expo.h"
[[ -f "$EXPO" ]] || {
  echo '[M14.9] pinned Ark public header absent; API declaration check SKIPPED'
  exit 0
}
require_decl() {
  local pattern="$1" label="$2"
  grep -Eq "$pattern" "$EXPO" || { echo "missing pinned JSNApi declaration: $label" >&2; exit 1; }
}
require_decl 'GetExportObjectFromOhmUrl\(EcmaVM \*vm, const std::string &ohmUrl, const std::string &key\)' 'GetExportObjectFromOhmUrl'
require_decl 'GetModuleNameSpaceWithModuleInfoForNormalApp\(EcmaVM \*vm, const std::string &file,' 'GetModuleNameSpaceWithModuleInfoForNormalApp'
require_decl 'Local<JSValueRef> Get\(const EcmaVM \*vm, const char \*utf8\)' 'ObjectRef::Get named property'
require_decl 'bool IsFunction\(const EcmaVM \*vm\)' 'JSValueRef::IsFunction'
require_decl 'Local<JSValueRef> Call\(const EcmaVM \*vm, Local<JSValueRef> thisObj, const Local<JSValueRef> argv\[\],' 'FunctionRef::Call'
echo '[M14.9] pinned JSNApi module-export and callable API declarations: PASS'
echo '[M14.9] no lifecycle callback invocation performed by this check'
