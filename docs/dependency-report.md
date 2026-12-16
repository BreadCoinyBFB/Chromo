# Chromo M1 — Dependency Integration Report (verified)

Everything below was observed on the target device (Redmi Pad 2, Termux, aarch64, Bionic, Clang 21.1.8) while building
the pinned sources, unless marked **not verified**. The first draft of this report (written without network access) has been replaced.

## Pinned sources (tag `OpenHarmony-v6.1-Release`, shallow clones, recorded by `scripts/pin-sources.sh`)
| Dir under third_party/ | Repo | Commit |
|---|---|---|
| arkcompiler_runtime_core | openharmony/arkcompiler_runtime_core | 66426da0babbd6ac55a9383540f585f01d7ef042 |
| arkcompiler_ets_runtime | openharmony/arkcompiler_ets_runtime | 82df239c077f028dfbae44adb708b23e02f3ae64 |
| arkcompiler_ets_frontend | openharmony/arkcompiler_ets_frontend | b8864e1dcb328c29ae0577ff5552e7cfbfc76acc |
| bounds_checking_function | openharmony/third_party_bounds_checking_function | 61baa7a3eb9347efca58397d1d0504faa96d79f0 |
| zlib (minizip sources) | openharmony/third_party_zlib | 0cf77473c9cf86828b6acce605875df81248fba5 |
Not vendored: only the dependency reference + `arkcompiler/PINNED_REVISION`. (`openharmony/build` was cloned during investigation and is not used.)

## Licensing
- runtime_core, ets_runtime, ets_frontend: `LICENSE` present, **Apache License 2.0** (header read).
- bounds_checking_function, third_party_zlib: `LICENSE` file present; **text not reviewed** in this milestone — review before redistribution.
- Chromo-owned code: MIT (`LICENSE`).

## Build-system findings (the main integration cost)
1. OpenHarmony builds with **GN + ninja inside the full OHOS tree**. ets_runtime has no CMake; runtime_core's CMake is stale (`libpandabase/CMakeLists.txt` missing).
2. ets_runtime's `ark_standalone_build` branch imports `$build_root/ark.gni` and `//build/third_party_gn/*`, which exist in **none** of the cloned repos (nor in `openharmony/build`). Not usable.
3. Decision: **Chromo-owned CMake** (`arkcompiler/CMakeLists.txt`) that transcribes source lists, defines and generator rules from the pinned GN files. Source lists are extracted mechanically by `scripts/extract-*.sh`; conditions are approximated by explicit path filters (documented in the scripts).
4. Code generation uses Ruby ERB templates (`isa/gen.rb` etc.). Termux Ruby 4.0 lacks `ostruct` and rejects legacy `ERB.new` arguments: shims in `scripts/rubyshim/` (OpenHarmony sources untouched).

## What was built (all natively, interpreter-only, release -O1)
| Stage | Output | Notes |
|---|---|---|
| 1 | libpandabase, securec | + `aligned_alloc` declaration shim |
| 2 | libziparchive (+ minizip from third_party_zlib), libpandafile | |
| 3 | ets_runtime engine (~450 files) + common_components | Intl ON, hybrid OFF, hilog/hitrace/QoS OFF, no JIT/AOT/debugger-profiler |
| 4 | **ark_js_vm** (14 MB, AArch64, /system/bin/linker64) | |
| 5 | **pandasm** (OpenHarmony assembler) | |
| 6 | **es2abc** (OpenHarmony JS/TS frontend, es2panda) | optimizer OFF; one documented stand-in class |

## Host packages (Termux)
clang cmake ninja make git python zip unzip zlib libicu binutils ruby nlohmann-json protobuf; ccache recommended (rebuilds). `gn` and `nodejs` are installed by `termux-setup.sh` but unused in M1.
ICU: Termux libicu 79.1 (Android-built) is used with Intl ON; the OHOS ICU extension header `ohos/init_data.h` is replaced by a shim.

## Runtime initialization requirements (observed)
- `ark_js_vm [options] file.abc`; default entry `_GLOBAL::func_main_0`; provides global `print`.
- Needs ICU libs at runtime (`libicuuc/i18n/data` from Termux). No OpenHarmony services (hilog, samgr, ...) are required.
- Chromo passes `--asm-interpreter=false` (the build has no compiler-generated asm-interpreter stubs; the VM default also ran a tiny program correctly, but which interpreter ran is unknown).

## Bytecode toolchain / compatibility
- `es2abc` (JS/TS -> .abc) and `pandasm` (assembly -> .abc) both emit ABC **13.0.1.0**; the pinned VM executes it. `chromo runtime-info` asks `es2abc --bc-version/--bc-min-version`.
- ArkTS (dynamic) in real projects: hvigor -> Node `ets-loader` -> JS/TS -> es2abc. The ets-loader step and the static-ArkTS compiler (ets2panda) are **not built** in M1.

## Android/Bionic adaptations
See `docs/bionic-adaptations.md` (numbered log: symptom, cause, fix).

## Not verified / out of scope
JIT/AOT/asm-interpreter on this device; threads/GC under load; bytecode optimizer; debugger/profiler; Windows/mac code paths; HAP execution (M2+).
