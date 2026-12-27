#!/usr/bin/env bash
# Verify the exact OpenHarmony-v6.1-Release worktrees restored by pin-sources.sh.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
check_repo() {
  local dir="$1" expected="$2" actual
  local path="$ROOT/third_party/$dir"
  if [[ ! -d "$path/.git" ]]; then
    echo "[M14.9] SKIPPED: missing pinned worktree third_party/$dir"
    return 2
  fi
  actual="$(git -C "$path" rev-parse HEAD)"
  if [[ "$actual" != "$expected" ]]; then
    echo "[M14.9] FAIL: $dir expected $expected, found $actual" >&2
    return 1
  fi
  echo "[M14.9] PASS: $dir $actual"
}
missing=0
check_repo arkcompiler_runtime_core 66426da0babbd6ac55a9383540f585f01d7ef042 || status=$?
status=${status:-0}; [[ $status -eq 2 ]] && missing=1; [[ $status -eq 1 ]] && exit 1
status=0
check_repo arkcompiler_ets_runtime 82df239c077f028dfbae44adb708b23e02f3ae64 || status=$?
[[ $status -eq 2 ]] && missing=1; [[ $status -eq 1 ]] && exit 1
status=0
check_repo arkcompiler_ets_frontend b8864e1dcb328c29ae0577ff5552e7cfbfc76acc || status=$?
[[ $status -eq 2 ]] && missing=1; [[ $status -eq 1 ]] && exit 1
status=0
check_repo bounds_checking_function 61baa7a3eb9347efca58397d1d0504faa96d79f0 || status=$?
[[ $status -eq 2 ]] && missing=1; [[ $status -eq 1 ]] && exit 1
status=0
check_repo zlib 0cf77473c9cf86828b6acce605875df81248fba5 || status=$?
[[ $status -eq 2 ]] && missing=1; [[ $status -eq 1 ]] && exit 1
if [[ $missing -eq 1 ]]; then
  echo '[M14.9] source identity check incomplete: one or more pinned worktrees absent'
  exit 2
fi
echo '[M14.9] all five OpenHarmony-v6.1-Release source revisions verified'
