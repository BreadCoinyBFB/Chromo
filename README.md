# Chromo
HarmonyOS Stage-model HAP emulator hosted in Termux (ARM64). Native C++/CMake; the real OpenHarmony ArkCompiler runtime
(no substitute interpreter, no Node.js for execution). Not an Android app.

## M1 status (native Ark runtime foundation)
Built and verified on a Redmi Pad 2 in Termux: `ark_js_vm` (engine), `pandasm`, `es2abc` from the pinned OpenHarmony-v6.1-Release
sources; JavaScript compiled by es2abc and hand-assembled bytecode both run through `chromo run-bytecode` with correct output.
Not yet done: ArkTS via ets-loader, HAP execution (M2), real-HAP `inspect` test. See docs/compatibility-and-results.md.

Docs: docs/INSTALL-TERMUX.md, docs/dependency-report.md, docs/compatibility-and-results.md, docs/bionic-adaptations.md.
Commands: `--version`, `doctor`, `runtime-info`, `inspect <app.hap>`, `run-bytecode <file.abc>`; `run` (M6) and `vnc` (M5) are not implemented.
