#!/usr/bin/env bash
# Shallow-clones the pinned OpenHarmony sources into third_party/ and records commits in
# arkcompiler/PINNED_REVISION.  Usage: scripts/pin-sources.sh OpenHarmony-v6.1-Release
# Existing clones are kept as-is.
set -euo pipefail
REF=${1:?usage: pin-sources.sh <tag, e.g. OpenHarmony-v6.1-Release>}
cd "$(dirname "$0")/.."; mkdir -p third_party arkcompiler; : > arkcompiler/PINNED_REVISION
# "<github repo> <local dir>"
while read -r repo dir; do
  [ -d third_party/$dir ] || git clone --depth 1 --branch "$REF" https://github.com/openharmony/$repo third_party/$dir
  echo "$dir $(git -C third_party/$dir rev-parse HEAD) ($REF)" | tee -a arkcompiler/PINNED_REVISION
  ls third_party/$dir/LICENSE* >/dev/null 2>&1 || echo "WARNING: no LICENSE file in $dir"
done <<'LIST'
arkcompiler_runtime_core arkcompiler_runtime_core
arkcompiler_ets_runtime arkcompiler_ets_runtime
arkcompiler_ets_frontend arkcompiler_ets_frontend
third_party_bounds_checking_function bounds_checking_function
third_party_zlib zlib
LIST
