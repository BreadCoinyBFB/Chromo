# Chromo M17.9 — R2b + R3 Android Ace Recovery

## Purpose
This overlay prepares a source-aware, fail-closed path from the pinned OpenHarmony Ace checkout to an Android ARM64 build. It does not claim the engine is already ported or compiled.

## Grounded audit facts (Redmi Pad 2 / Termux)
- Ace commit is exactly `0fbc1ee935716b676dbbcd3d0bb1f10301e2214d`.
- Termux clang/clang++ target `aarch64-unknown-linux-android24`.
- Ninja 1.13.2 exists.
- GN, `repo`, and `hb` are absent.
- The audited tree has no `build/ohos.gni` OpenHarmony build root and no full `foundation/arkui/ace_engine` source layout.
- Existing `build-m14.9/build.ninja` is not evidence of an Ace GN graph; it is a CMake graph.
- Upstream Ace `BUILD.gn` imports `//build/ohos.gni`; Ace's own build helpers use `ohos_shared_library` / `ohos_source_set`. The preview adapter also depends on OHOS-specific window manager, Rosen, hilog, resource manager and related components.

## R2b implementation in this overlay
1. `scripts/m17.9-r2b-r3-preflight.py` audits the actual project and emits JSON/Markdown reports.
2. It records observed imports and target declarations but explicitly does not select targets by name.
3. It fails closed unless GN, Ninja, the Android/Bionic compiler, exact Ace revision, and a real OpenHarmony source/build root are all present.
4. Upstream Ace files are not modified. Chromo's Android adapter must be a separate port layer; OHOS service dependencies must be replaced by Chromo implementations or intentionally excluded with source-level evidence.

## R3 implementation in this overlay
- `scripts/m17.9-r3-verify-ace-elf.sh` checks each explicitly supplied artifact for ELF64, AArch64, DYN shared-object type and rejects obvious glibc/Linux loader dependencies.
- It does not claim Android runtime compatibility merely from ELF headers. All DT_NEEDED dependencies, undefined symbols, Android API availability and on-device `dlopen` must still be checked.
- Use the existing `scripts/m17.9-ace-build-link.py` after a genuine GN graph exists. Supply exact target labels and output paths discovered from that graph; do not guess.

## Install
```sh
cd ~/Chromo
tar -xzf ~/storage/downloads/Chromo-M17.9-R2b-R3-Android-Ace-Recovery.tar.gz -C .
python3 scripts/m17.9-r2b-r3-preflight.py --root "$HOME/Chromo"
```

## Current expected result from the supplied audit
The preflight will remain BLOCKED because GN and the complete OpenHarmony build root are absent. This is intentional. Do not create an empty `build/ohos.gni`, fake target, or placeholder library to make the checks green.

## What is needed to proceed to a real graph
- GN executable compatible with the pinned OpenHarmony release.
- Complete matching OpenHarmony source/build root, including `build/ohos.gni`, product metadata, and all source repositories required by Ace imports/dependencies.
- A documented Chromo Android platform configuration and Android-compatible dependency closure. The current upstream `is_ohos` configuration is not equivalent to Android/Bionic.
- Exact source-specific GN args and toolchain label, established from the actual build metadata rather than guessed.

## Acceptance gates
- R2b PASS: generated Ninja graph demonstrably contains upstream Ace source compilation units under an Android/Bionic toolchain; inspect `gn desc`, compile commands and graph outputs.
- R3 PASS: actual Ace shared objects compile; verify AArch64 ELF, dynamic dependencies, unresolved symbols, exported bridge symbols and successful on-device loading.
- Neither gate proves original HAP rendering. That remains a later runtime/rendering acceptance step.
