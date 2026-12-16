#!/usr/bin/env bash
# Builds everything for M1 in order and runs the tests. Needs: scripts/termux-setup.sh run once, pinned sources present
# (scripts/pin-sources.sh OpenHarmony-v6.1-Release). Long (about 1-2 hours cold on a tablet); keep the screen on and
# run `termux-wake-lock` first. Safe to interrupt and rerun (ccache + ninja resume).
set -euo pipefail
cd "$(dirname "$0")/.."
scripts/build-chromo.sh
for s in stage4 stage5 stage6; do scripts/build-ark.sh $s; done
cmake --build build --target chromo
export PATH="$PWD/build:$PATH"
tests/run_tests.sh build/chromo
tests/test-ark.sh
