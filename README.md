# Chromo
HarmonyOS Stage-model HAP emulator hosted in Termux (ARM64). Native C++/CMake; real OpenHarmony ArkCompiler runtime (no substitute interpreter). Not an Android app.

**M1 status:** CLI + HAP inspector + ABC validator + runtime bridge are written and tested on x86_64 with synthetic fixtures. The Ark runtime itself is **not yet built or run** — see docs/.

## Termux install
```
git clone <this repo> Chromo && cd Chromo
scripts/termux-setup.sh
scripts/build-chromo.sh
build/chromo doctor
```
Commands: `--version`, `doctor`, `runtime-info`, `inspect <app.hap>`, `run-bytecode <file.abc>` (set `CHROMO_ARK_VM`), `run`/`vnc` (later milestones).
Docs: docs/dependency-report.md, docs/compatibility-and-results.md
