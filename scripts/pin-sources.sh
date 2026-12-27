#!/usr/bin/env bash
# Restore pinned OpenHarmony source worktrees and record exact commits.
# Usage: scripts/pin-sources.sh OpenHarmony-v6.1-Release
set -euo pipefail
REF=${1:?usage: pin-sources.sh <tag, e.g. OpenHarmony-v6.1-Release>}
cd "$(dirname "$0")/.."
mkdir -p third_party arkcompiler
: > arkcompiler/PINNED_REVISION

restore_repo() {
  local repo="$1" dir="$2" expected="$3" dest="third_party/$2"
  if [ ! -d "$dest/.git" ]; then
    rm -rf "$dest"
    git clone --depth 1 --branch "$REF" "https://github.com/openharmony/$repo" "$dest"
  else
    # Existing folders may be sparse or have missing tracked files. Rehydrate the pinned worktree.
    git -C "$dest" sparse-checkout disable >/dev/null 2>&1 || true
    git -C "$dest" fetch --depth 1 origin "$REF" >/dev/null 2>&1 || true
    git -C "$dest" reset --hard "$REF" >/dev/null 2>&1 || git -C "$dest" reset --hard HEAD >/dev/null
  fi
  if [ ! -e "$dest/$expected" ]; then
    echo "ERROR: $dest/$expected is still missing after restoring $REF" >&2
    exit 1
  fi
  local commit
  commit=$(git -C "$dest" rev-parse HEAD)
  echo "$dir $commit ($REF)" | tee -a arkcompiler/PINNED_REVISION
}

restore_repo arkcompiler_runtime_core arkcompiler_runtime_core templates/plugin_options.yaml
restore_repo arkcompiler_ets_runtime arkcompiler_ets_runtime ecmascript/js_vm/main.cpp
restore_repo arkcompiler_ets_frontend arkcompiler_ets_frontend es2panda/aot/main.cpp
restore_repo third_party_bounds_checking_function bounds_checking_function src/fscanf_s.c
restore_repo third_party_zlib zlib contrib/minizip/unzip.c
