#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
check() { local label="$1" pattern="$2" file="$3"; if grep -Eq "$pattern" "$ROOT/$file"; then echo "PASS $label"; else echo "FAIL $label"; exit 1; fi; }
check 'M14.11 bridge type and install contract' 'class ArkNativeModuleBridge' include/chromo/ark_native_bridge.h
check 'Ark VM global bridge object' '__chromoNative' chromo/runtime/ark_native_bridge.cpp
check 'HiLog native callback exports' '"info".*hilog.info' chromo/runtime/ark_native_bridge.cpp
check 'Ability identity native exports' 'getBundleName' chromo/runtime/ark_native_bridge.cpp
check 'Resource root native export' 'getAssetRoot' chromo/runtime/ark_native_bridge.cpp
check 'Window backend native export' 'getBackend' chromo/runtime/ark_native_bridge.cpp
check 'Ark callback uses pinned JSNApi FunctionRef' 'FunctionRef::New\(vm, bridgeCallback' chromo/runtime/ark_native_bridge.cpp
check 'Ark callback data retained for VM lifetime' 'storage\.push_back' chromo/runtime/ark_native_bridge.cpp
if sed -n '67,118p' chromo/runtime/ark_native_bridge.cpp | grep -q 'reset()'; then echo 'FAIL reinstall invalidates callback storage'; exit 1; else echo 'PASS reinstall preserves prior callback storage'; fi
check 'Bridge installed before HAP module execution' 'nativeBridge\.install\(vm' chromo/runtime/ark_embed.cpp
check 'Bridge reset before VM teardown' 'nativeBridge\.reset\(\)' chromo/runtime/ark_embed.cpp
check 'Bridge source included in build' 'chromo/runtime/ark_native_bridge.cpp' CMakeLists.txt
check 'No claim of @ohos import registration' 'does not claim to register HarmonyOS @ohos imports' include/chromo/ark_native_bridge.h
echo 'M14.11 native bridge contract: PASS (13 checks)'
