#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
check(){ if grep -Eq "$2" "$ROOT/$3"; then echo "PASS $1"; else echo "FAIL $1"; exit 1; fi; }
check 'HAP preview identifies itself explicitly' 'CHROMO HAP RESOURCE PREVIEW' chromo/runtime/vnc.cpp
check 'Ark session status is visible in preview' 'Ark session: ' chromo/runtime/vnc.cpp
check 'Ark runtime diagnostic is visible' 'Ark: ' chromo/runtime/vnc.cpp
check 'Preview does not claim original ArkUI rendering' 'original ArkUI tree and HAP callbacks are not accepted' chromo/runtime/vnc.cpp
check 'VNC inspect states source-compatible boundary' 'source-compatible native UI; other HAPs use resource preview' chromo/runtime/vnc.cpp
check 'Transport acceptance test covers RFB 3.8' 'RFB 003.008' tests/m14.12_vnc_hap_transport.py
check 'Transport acceptance test covers reconnect' 'disconnect and reconnect' tests/m14.12_vnc_hap_transport.py
check 'Calc Demo uses source-compatible renderer' 'makeCalcDemoCompatibilityRoot' chromo/runtime/vnc.cpp
check 'Compatibility renderer does not claim HAP bytecode execution' 'original HAP bytecode/framework callbacks are NOT executed' chromo/runtime/vnc.cpp
check 'Transport acceptance test disclaims ArkTS execution' 'original HAP ArkTS execution remains unaccepted' tests/m14.12_vnc_hap_transport.py
echo 'M14.12 HAP VNC contract: PASS (10 checks)'
