# Runtime compatibility report & test results

All results below were produced by the project owner on the target device (Redmi Pad 2, Termux, aarch64, Bionic,
Android 16 kernel 6.12) unless marked "authoring sandbox". Nothing here is asserted without a recorded run.

## Verified on the device
- Chromo CLI builds (CMake, Clang 21.1.8) and passes `tests/run_tests.sh` (14/14 on aarch64; the x86-only wrong-arch test is skipped).
- `chromo doctor`: all OK (aarch64, Termux, Bionic, ICU libs found, ark_js_vm = AArch64 ELF, interpreter /system/bin/linker64).
- Pinned OpenHarmony-v6.1-Release sources (runtime_core 66426da0, ets_runtime 82df239c, ets_frontend b8864e1d) build natively:
  stage 1 libpandabase/securec, stage 2 libziparchive+minizip+libpandafile, stage 3 ets_runtime engine (Intl ON, C interpreter),
  stage 4 `ark_js_vm` (14 MB), stage 5 `pandasm`.
- `ark_js_vm` initializes the runtime: corrupt `.abc` files are rejected with OpenHarmony's own pandafile diagnostics (exit 134, VM's failure path).
- **Real bytecode executes:** `pandasm tests/bytecode/hello.pa out.abc` (ABC version 13.0.1.0, 292 bytes) then
  `chromo run-bytecode out.abc` printed `hello from ark bytecode`, runtime exit status 0 (also directly with `ark_js_vm --asm-interpreter=false`).

## Frontend -> runtime (verified on the device)
`es2abc --output js_hello.abc tests/js/hello.js` (OpenHarmony frontend built from the pinned sources; ABC 13.0.1.0, 708 bytes) then
`chromo run-bytecode js_hello.abc` printed `hello from es2abc` and `fib(20)=6765`, runtime exit status 0.

## ArkTS-subset fixture (verified on the device)
`arkts/hello-world/entry.ets` (typed functions/const, no ArkUI) copied to `.ts` and compiled with `es2abc --extension ts` (ABC 13.0.1.0, 792 bytes);
`chromo run-bytecode` printed `hello from the ArkTS fixture` and `fib(20)=6765`, exit 0. This skips the Node-based ets-loader step of real HAP builds.
`chromo runtime-info` reports bytecode version 13.0.1.0 and minimum `0.0.0.2` (as printed by es2abc; the meaning of 0.0.0.2 and of
`pandasm --version` = `Ark version 0.0.0` was not investigated; likely defaults from the generated version header).
tests/test-ark.sh: 9/9 assertions passed on the device before this fixture became an assertion.

## Observed on the device (tests/test-ark.sh, 7/7 assertions passed)
- Assertions: assemble hello.pa; `chromo run-bytecode` exit 0 with exact output; identical second run; junk, truncated (100-byte) and
  header-only .abc rejected by chromo itself with exit 1 before the VM is launched.
- Uncaught JS error (`tryldglobalbyname "chromo_no_such_global"`): VM prints `ReferenceError: chromo_no_such_global is not defined`
  with a stack frame mapped to the .pa line, runtime exit status 255, chromo exit 6. (Earlier chromo wrongly blamed bytecode version; fixed.)
- Missing default entry point (function not named func_main_0): VM aborts, signal 6, `F/pandafile: Invalid file offset, from method:
  GetSpanFromId`; chromo exit 5.
- `ark_js_vm hello.abc` with the VM's default (asm interpreter) printed the correct output, exit 0. We cannot tell whether the asm
  interpreter or a fallback ran (no compiler-generated stubs in this build), so chromo passes `--asm-interpreter=false` explicitly.

## Real HAP inspection baseline (owner-provided run)
The project owner ran the previous `chromo inspect` build against `harmoniser-final-93a34b8-emulator-unsigned.hap` (SHA-256 `dd71b8b033e7267a102b2f84ba568d0e42d5fdff59bf1c7e30d50d5020a8e957`). The package was recognized as a Stage-model HAP with bundle `com.hackyeah.capsules`, version `1.0.0`, entry module `entry`, main ability `EntryAbility`, phone device type, two embedded ABC files (`ets/widgets.abc`, `ets/modules.abc`), three ARM64 native libraries, and 11 resource entries. The archive listing independently showed 21 ZIP entries.

The enhanced M1 inspector now extracts and validates each embedded ABC header and parses each native library's ELF dynamic section. The enhanced analyzer still needs to be rerun against this exact HAP on the target Termux device; the previous run did not include ABC-version or DT_NEEDED analysis.

## Not yet verified
- ArkTS through the real ets-loader (Node) step; static ArkTS (ets2panda).
- Which interpreter actually runs when the VM default is used (see above).
- Enhanced ABC-version compatibility and ELF dependency output against the owner's real HAP (rerun required after updating Chromo).
- Programs beyond a single call; GC pressure; threads.

## Known limitations
ZIP64/encrypted zips; no signature verification; JSON5 subset; resources.index not parsed; hand-assembled bytecode is not ArkTS;
JIT/AOT/debugger/profiler disabled; hilog/QoS/hitrace off; `SetHwIcuDirectory` is a no-op; see docs/bionic-adaptations.md.
