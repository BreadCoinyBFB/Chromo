# Bionic / Termux adaptations (running log)
Each entry: symptom -> cause -> fix -> where. OpenHarmony sources are never edited.

1. **Ruby 4 lacks `ostruct`** (gen.rb: `uninitialized constant OpenStruct`) -> stdlib gem removed, `gem` itself broken -> `scripts/rubyshim/ostruct.rb` loaded via RUBYOPT in `scripts/gen-base.sh`.
2. **Ruby 4 ERB signature** (`ERB.new` given 3 args, expected 1) -> positional legacy args removed -> `scripts/rubyshim/erb_compat.rb`.
3. **`aligned_alloc` undeclared** (platforms/unix/libpandabase/mem.cpp:110) -> Bionic declares it only for API >= 28; Termux default is lower -> `arkcompiler/compat/chromo_bionic_compat.h` declares it, force-included via `-include`. Requires Android >= 9 at runtime.
4. `$TMPDIR` must be used instead of `/tmp` in Termux (scripts/docs).

## Stage 2 (libpandafile) notes
- isa_combine == `combine.rb -d isa.yaml -o gen/isa/isa.yaml` (no plugins enabled). Possible Ruby-4 issue: Psych 4 rejects YAML aliases by default.
- libpandafile built from `libarkfile_sources` (18 files) without `ERROR_AS_FATAL` (that define belongs to the *_runtime_static variant; revisit when linking ets_runtime).
5. Force-include flag must be written `SHELL:-include <path>` in CMake (two-word option otherwise gets split/de-duplicated and clang receives a bare `-include`, error `'-MD' file not found`).
6. libziparchive needs `contrib/minizip/unzip.h`, which Termux's zlib package does not ship -> clone openharmony/third_party_zlib (pinned), build `ioapi.c`+`unzip.c` as `chromo_minizip` with `IOAPI_NO_64` (Bionic fopen64 avoidance) and `-idirafter` so the repo's zlib.h does not shadow Termux's.

## Stage 3 (ets_runtime engine) decisions -- first attempt, UNVERIFIED
- Source lists are extracted mechanically from BUILD.gn (scripts/extract-ecma-sources.sh); GN conditions are approximated by path filters, not evaluated.
- Config follows GN's `target_os=="android"` branch: ANDROID_PLATFORM, PANDA_TARGET_ANDROID, PANDA_TARGET_UNIX, PANDA_USE_FUTEX; `ohos/` platform sources.
- Intl OFF (ARK_NOT_SUPPORT_INTL_GLOBAL), hybrid OFF, hilog/hitrace/QoS OFF, release (no debugger/profiler), LTO OFF.
- DEVIATION/RISK: EXCLUDE_C_INTERPRETER is NOT defined (upstream defines it on Android arm64, relying on compiler-generated asm-interpreter stubs). We keep the C interpreter and must run the VM with the asm interpreter disabled.
- Not yet included: compiler stub/mock-stub sets (ecmascript/compiler), common_components set; expect undefined symbols at link (stage 4).
7. **Clang 21 hard errors in OpenHarmony C++** (stage 3): `-Wc++11-narrowing` (enum values like -1 into size_t/uint16_t in global_env_*.h; ints in initializer lists) and `-Wmissing-template-arg-list-after-template-kw` are errors by default in Clang 21 but not in OHOS's older clang; `-w` does not silence them -> explicit `-Wno-...` flags in arkcompiler/CMakeLists.txt.
8. `ecmascript/platform/unix/ohos/memory.cpp` needs OHOS-musl `M_*` mallopt constants -> use `unix/linux/memory.cpp` (extract filter).
