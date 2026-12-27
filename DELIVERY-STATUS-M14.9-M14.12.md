# Chromo M14.9–M14.12 — verified delivery status

Date: 2026-12-24

This is a source/workbase delivery, **not a completed Chromo release**.

## Verified now

- Host Release build: PASS (`cmake --build ... --target chromo` reached 100%).
- Host regression suite: PASS, 412 passed / 0 failed.
- Original `Calc_Demo.hap`: included; ZIP inspection passes.
- HAP metadata: stage model, bundle `ohos.samples.distributedcalc`, module `entry`, MainAbility `MainAbility`, ABC `ets/modules.abc` (ABC version 12.0.6.0; 93,540 bytes).

## Not passed

- Embedded OpenHarmony Ark runtime: unavailable in this host build.
- Original HAP ABC execution: NOT RUN successfully; explicit invocation reports `Embedded Ark available: NO` and `ABC module executed: NO`.
- Real Ability bootstrap/framework arguments and persistent app context: not accepted.
- HarmonyOS native-module bridge: not accepted.
- Runtime-driven ArkUI render: not accepted.
- HAP ArkUI hit-testing/callbacks through VNC: not accepted.
- Redmi Pad 2 4G end-to-end release test: not run.

## Why the Ark build is blocked in this environment

The source archive intentionally omits the five upstream OpenHarmony worktrees. `CHROMO_BUILD_ARK=ON` requires these pinned repositories under `third_party/` plus generated Ark headers/source lists. This environment cannot resolve `github.com`, so it cannot fetch them. The Termux build recipe is `scripts/build-ark.sh`; it restores the pinned OpenHarmony-v6.1-Release sources, generates files, configures the embedded Ark build, and runs Ark engine acceptance.

## Required next engineering gate

Build the Ark-enabled target from the complete pinned source worktrees, then use the resulting runtime diagnostics to fix the actual Calc_Demo HAP bootstrap/import path. Only after that can M14.9–M14.12 be implemented and accepted against the original HAP.

## Additional engineering increment — persistent Ark VM ownership

- Added `EmbeddedArkSession`, an explicit owner for a live OpenHarmony `EcmaVM`.
- Module execution now retains the VM for the lifetime of the session instead of unconditionally destroying it at the end of each `execute()` call.
- Added deterministic VM teardown through the session implementation destructor and an idempotent explicit `shutdown()` path.
- Kept `executeWithEmbeddedArk()` as a one-shot compatibility wrapper; foreground application hosts must own `EmbeddedArkSession` directly to preserve state across operations.
- Added a regression contract that rejects per-call VM destruction.
- Host build: PASS. Host regression suite: 413 PASS / 0 FAIL.
- **Not yet accepted:** the embedded Ark build was not available in this environment; the new session has not been compiled against the pinned Ark headers, and it is not yet wired into the VNC foreground-app host. `Calc_Demo.hap` execution and ArkUI rendering remain unverified.

## M14.11 — Ark VM native callback bridge (host-side increment)

- Added `ArkNativeModuleBridge`, installed into the persistent Ark VM before HAP entry execution.
- Exposes `globalThis.__chromoNative` namespaces for HiLog, Ability identity, resource root, and VNC backend identity.
- Uses public pinned Ark APIs (`FunctionRef::New`, `ObjectRef::Set`, `JSNApi::GetGlobalObject`) and retains callback data until VM teardown.
- Host Release build: PASS.
- Existing regression suite: 413 PASS / 0 FAIL.
- M14.11 source contract: 13 checks PASS.
- Not yet verified: Ark-enabled compilation, real HAP invocation of these callbacks, and automatic `@ohos.*` import resolution. The pinned JSNApi public header has no public `RegisterNativeModule()` entry point; no such call is fabricated.

## M14.12 — HAP VNC transport acceptance increment

- `vnc serve-hap` now displays the persistent Ark session status and runtime diagnostic in its explicitly labelled HAP Resource Preview.
- RFB ServerInit now uses the selected foreground server name, so HAP preview sessions identify themselves as `Chromo HAP Resource Preview` rather than the generic M5 demo name.
- Added a live transport test against the included original `Calc_Demo.hap`: RFB 3.8 handshake, 640x360 framebuffer, keyboard event, pointer down/up, disconnect, and reconnect.
- Host Release build: PASS.
- Existing regression runner: 413 PASS / 0 FAIL.
- M14.11 native bridge contract: 13 checks PASS.
- M14.12 source contract: 8 checks PASS.
- M14.12 live VNC transport test: 4 checks PASS.
- The transport test explicitly does **not** establish original ArkUI rendering.

Still not verified: Ark-enabled compilation/execution, automatic `@ohos.*` module resolution, real Ability framework arguments, original Calc Demo ArkUI tree rendering, HAP ArkTS event callbacks, ArkUI hit-testing/state updates, and Redmi Pad 2 4G end-to-end execution. The VNC content remains a resource preview, not the original calculator UI.
