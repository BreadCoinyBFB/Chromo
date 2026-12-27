#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
header="$root/include/chromo/ark_embed.h"
source="$root/chromo/runtime/ark_embed.cpp"
fail(){ echo "FAIL m14.9-persistent-ark-session: $*" >&2; exit 1; }
grep -q 'class EmbeddedArkSession' "$header" || fail 'session API missing'
grep -q 'EmbeddedArkSession(EmbeddedArkSession&&) noexcept' "$header" || fail 'move ownership contract missing'
grep -q 'EmbeddedArkResult EmbeddedArkSession::execute' "$source" || fail 'session execution method missing'
grep -q 'impl_->vm = vm' "$source" || fail 'VM is not retained by session'
grep -q 'DestroyJSVM(static_cast<panda::EcmaVM\*>(vm))' "$source" || fail 'session VM destructor missing'
if grep -q 'DestroyJSVM(vm)' "$source"; then fail 'VM is still destroyed at end of every execute call'; fi
echo 'PASS m14.9-persistent-ark-session-contract'
