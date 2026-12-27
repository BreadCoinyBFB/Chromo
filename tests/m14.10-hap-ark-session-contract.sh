#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
fail(){ echo "FAIL: $*" >&2; exit 1; }
grep -q 'class HapArkApplicationSession' "$root/include/chromo/hap_ark_session.h" || fail 'foreground HAP session API missing'
grep -q 'EmbeddedArkSession ark_' "$root/include/chromo/hap_ark_session.h" || fail 'persistent Ark owner missing'
grep -q 'std::vector<uint8_t> abc_' "$root/include/chromo/hap_ark_session.h" || fail 'ABC lifetime ownership missing'
grep -q 'module.logicalName == "ets/modules.abc"' "$root/chromo/runtime/hap_ark_session.cpp" || fail 'entry ABC selection missing'
grep -q 'package.stage.normalizedSourceEntry' "$root/chromo/runtime/hap_ark_session.cpp" || fail 'stage Ability entry binding missing'
grep -q 'ark_.shutdown()' "$root/chromo/runtime/hap_ark_session.cpp" || fail 'deterministic session teardown missing'
grep -q 'chromo/runtime/hap_ark_session.cpp' "$root/CMakeLists.txt" || fail 'session host not built'
echo 'M14.10 foreground HAP Ark session contract: PASS (7 checks)'
grep -q 'HapArkApplicationSession arkApplication' "$root/chromo/runtime/vnc.cpp" || fail 'VNC foreground host does not own HAP session'
grep -q 'arkApplication.start(package, arkError)' "$root/chromo/runtime/vnc.cpp" || fail 'VNC HAP startup is not wired'
grep -q 'arkApplication.shutdown()' "$root/chromo/runtime/vnc.cpp" || fail 'VNC teardown is not wired'
echo 'M14.10 VNC foreground ownership contract: PASS (3 checks)'
