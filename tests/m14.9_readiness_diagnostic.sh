#!/usr/bin/env bash
# M14.9 readiness diagnostic. This intentionally reports BLOCKED while the
# source tree lacks verified Ability/framework/ArkUI/VNC end-to-end execution.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
need_file() { [ -s "$ROOT/$1" ] || { echo "[M14.9] BLOCKED: missing $1"; exit 2; }; }
need_file chromo/runtime/ark_embed.cpp
need_file include/chromo/ark_embed.h
need_file chromo/runtime/lifecycle.cpp
need_file chromo/runtime/arkui.cpp
need_file chromo/runtime/vnc.cpp
need_file docs/M14.7-M14.9-IMPLEMENTATION-STATUS.md

if grep -q 'Remaining M14.9 blockers' "$ROOT/docs/M14.7-M14.9-IMPLEMENTATION-STATUS.md"; then
  echo '[M14.9] BLOCKED: source status still records Ability/framework/ArkUI/VNC integration as unfinished.'
  echo '[M14.9] This diagnostic does not substitute for launching the original HAP.'
  exit 2
fi

echo '[M14.9] Status document no longer contains the known blocker marker.'
echo '[M14.9] Manual end-to-end validation is still required; no automatic PASS is issued.'
exit 3
