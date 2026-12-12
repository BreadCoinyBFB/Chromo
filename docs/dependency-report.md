# Chromo M1 — Dependency Integration Report

> **STATUS: PARTLY VERIFIED (see 'Verified' section; the rest is still from memory).**
> **STATUS (original note):** The authoring sandbox had no network access, so none of the three
> OpenHarmony repositories were cloned or inspected. Everything under "Expected" is from the
> author's background knowledge and **must be checked** against the pinned revision
> (`scripts/pin-sources.sh <ref>` then read each repo's `LICENSE`, `BUILD.gn`, `bundle.json`).

## Repositories
| Repo | Role | License (expected, verify) |
|---|---|---|
| arkcompiler_runtime_core | Panda core: libpandabase, libpandafile (ABC format), verifier, assembler | Apache-2.0 |
| arkcompiler_ets_runtime | JS/ArkTS engine, `ark_js_vm`, `ark_aot_compiler`, JSNApi | Apache-2.0 |
| arkcompiler_ets_frontend | `es2abc`/es2panda (JS/TS → ABC); ets2panda for static ArkTS | Apache-2.0 |

## Expected dependencies (verify)
- Build: **GN + ninja** (OpenHarmony `build` repo, prebuilt clang/GN toolchains). Not CMake; Chromo's CMake builds only Chromo-owned code.
- Third-party: zlib, ICU (`third_party_icu`), bounds_checking_function (securec), likely libuv, cJSON/json, possibly protobuf/openssl for tooling targets.
- ets_runtime expects a *consistent revision* of runtime_core; frontend and runtime must match for ABC version compatibility.

## Android/Termux risks (the real work for M1)
1. **Build system**: GN files assume the OHOS tree layout (`//third_party/...`, `//build/...`). Standalone use needs a minimal GN tree or a hand-written CMake/GN wrapper. Largest unknown; may deviate from "no full OpenHarmony checkout".
2. **Toolchain**: OHOS prebuilt toolchains are x86_64 Linux hosts; they will not run in Termux. Build in Termux with `clang`, or cross-compile on a desktop with the Android NDK (Bionic target) and copy binaries.
3. **libc**: OHOS uses musl; Termux uses Bionic. Check for `__MUSL__` guards, `mallinfo`, `pthread_*`/`sched_*` extras, `/proc` assumptions, `memfd`/`mmap` flags, `getauxval`, `ucontext`.
4. **ICU**: Termux `libicu` (Android-built) should satisfy API needs but version must match headers used at build. Android also ships a system ICU that must not be mixed.
5. **Ark JIT/AOT**: disable (interpreter-only) for M1; AOT/JIT use arch-specific codegen and W^X mappings that may be restricted.
6. **Execution**: Android 10+ blocks exec from app data dirs in apps, but Termux binaries are built for it; use Termux-built binaries (not downloaded desktop/OHOS ones).

## Initialization requirements (verify in source)
Standalone `ark_js_vm` takes an `.abc` file (entry point default `_GLOBAL::func_main_0`), provides `print`, and needs no OHOS services. Embedding via `JSNApi::CreateJSVM` with `RuntimeOption` is the M2+ path; M1 uses `ark_js_vm` as a subprocess (deviation, below).

## Bytecode toolchain
ArkTS (dynamic) in real projects: hvigor → ets-loader (Node/TS tooling) → JS → es2abc → `.abc`. ABC header carries a 4-byte version; the runtime rejects unsupported versions. Chromo reads and reports it but never guesses compatibility.

## Deviations from the proposed layout
- No `arkcompiler/` source copy; reference + `third_party/` clones.
- Only `core/ hap/ runtime/ diagnostics/` dirs created (others deferred per rule 9). `include/chromo/` holds public headers; `chromo/core/main.cpp` is the CLI.
- `chromo run-bytecode` spawns `ark_js_vm` rather than embedding the VM (embedding needs M1 build to succeed first).
- `chromo run` / `vnc` exist as explicit "not implemented" errors.


## Verified from the cloned sources (tag OpenHarmony-v6.1-Release, user's Termux survey)
Pinned commits: runtime_core 66426da0, ets_runtime 82df239c, ets_frontend b8864e1d (full hashes in arkcompiler/PINNED_REVISION).
- **Licenses:** all three LICENSE files are Apache-2.0.
- **ets_runtime** bundle deps: runtime_core, icu, zlib, bounds_checking_function, libuv, json, c_utils, hilog, hitrace, ffrt, qos_manager and OHOS services (ipc, samgr, access_token...). **GN only, 0 CMake files.** Only 1 file mentions Android (its BUILD.gn).
- **ark_js_vm** target: `ecmascript/js_vm:ark_js_vm`; BUILD.gn has host builds for Linux, mac (arm64/x64) and mingw_x86_64. **No Android/Bionic target.**
- **runtime_core** deps incl. bounds_checking_function, zlib, icu, vixl, elfio, openssl, libuv, musl. Has GN (dynamic runtime libs: libpandabase, libpandafile, ...) plus CMake (564 files, believed to be static_core / ArkTS 2.0 -- unverified).
- **ets_frontend**: es2panda (BUILD.gn) and ets2panda (40 CMake files); deps incl. protobuf, typescript, icu.
- **Implication:** M1 needs either a standalone GN build under Termux or a Chromo-owned CMake build of selected sources. Decision pending the standalone-build survey.

## Verified build-system blockers (OpenHarmony-v6.1-Release)
1. `ets_runtime` standalone branch (`ark_standalone_build=true`) imports `$build_root/ark.gni` and `//build/third_party_gn/*`; **neither exists** in runtime_core, ets_runtime, ets_frontend or the `build` repo checkout. Standalone GN mode is unusable as shipped.
2. `ets_runtime` has **no CMake**; `libark_jsruntime` lists ~534 `ecmascript/*.cpp` sources in BUILD.gn plus generated code.
3. runtime_core top-level CMake `add_subdirectory(libpandabase)`, but **`libpandabase/CMakeLists.txt` does not exist**. `libpandafile` and `libziparchive` do have CMakeLists.
4. Code generation uses Ruby `.erb` templates (`isa/gen.rb`, `pandafile_isapi.rb`, `ecma_isa.yaml`). Ruby is available in Termux (4.0.10); stdlib gem compatibility (e.g. ostruct) is unverified.
5. AOT/JIT references LLVM prebuilts (`//prebuilts/ark_tools`) -- must be disabled (interpreter-only).
Decision: Chromo-owned CMake port, staged: securec -> libpandabase -> generators -> libpandafile/libziparchive -> ecmascript -> js_vm. Third-party sources cloned so far: bounds_checking_function, build (v6.1-Release).

## Adaptations log (Termux/Bionic) -- each verified on the device unless marked
0. Ruby 4.0: `ostruct` not in stdlib and `gem` itself is broken without it -> `scripts/rubyshim/ostruct.rb`; legacy `ERB.new(str, nil, trim)` -> `scripts/rubyshim/erb_compat.rb`. Result: `scripts/gen-base.sh` generates all six libpandabase headers on-device. (verified)
1. `aligned_alloc` undeclared (Bionic API<28 guard) -> `arkcompiler/compat/chromo_bionic_compat.h`, force-included. (applied; verification pending)
