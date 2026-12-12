# Runtime compatibility report & test results

## Executed (x86_64 Linux, g++ 13, zlib) — `tests/run_tests.sh`: 15 passed, 0 failed
HAP inspection (zip + JSON5 metadata, stage/FA detection, abc/so/resources listing, bad-zip/missing-file errors),
ABC header validation (magic, version, size consistency), CLI exit codes, VM ELF arch/interpreter guard,
and the spawn/capture/exit-status bridge (using /bin/echo and /bin/false as stand-ins, **not Ark**).

## NOT executed
- Build on ARM64 / Termux / Bionic; CMake build (cmake absent in sandbox; g++ used directly).
- Cloning or building any OpenHarmony repo; ark_js_vm; es2abc; compiling the ArkTS fixture.
- Real `.abc` execution, runtime init, real HAP files, `__BIONIC__` code path.

**Therefore acceptance criteria 1–3 are NOT met; 4 and 5 are met only against synthetic HAPs; 6 is partly met (`doctor`).**

## Known limitations
ZIP64 and encrypted zips unsupported; signature blocks not verified; JSON5 parser is a subset; resources.index not parsed; `inspect` exit 3 = unsupported features found.

## Next steps (in order)
1. Run `scripts/termux-setup.sh`, `scripts/build-chromo.sh` on the tablet; report results.
2. `scripts/pin-sources.sh <ref>`; read licenses/BUILD.gn; build `ark_js_vm` + `es2abc` for Bionic.
3. Compile fixture, `CHROMO_ARK_VM=... chromo run-bytecode hello.abc`, record output.
