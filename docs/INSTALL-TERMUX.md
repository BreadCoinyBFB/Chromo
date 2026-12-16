# Installing and building Chromo M1 in Termux (aarch64)
Tested on Redmi Pad 2 (Android 16 kernel), Termux packages as of December 2026. Cold full build: 1-2 hours; keep the screen on,
run `termux-wake-lock`, use `termux-change-repo` if a mirror rate-limits you (HTTP 429).

    pkg update -y && pkg install -y git
    git clone <repo> ~/Chromo && cd ~/Chromo
    scripts/termux-setup.sh                      # clang cmake ninja make git python zip unzip zlib libicu binutils ruby nlohmann-json ...
    pkg install -y protobuf ccache               # protobuf for es2abc; ccache makes rebuilds fast
    scripts/pin-sources.sh OpenHarmony-v6.1-Release
    termux-wake-lock
    scripts/build-all.sh                         # chromo CLI + ark_js_vm + pandasm + es2abc, then runs the tests

Individual stages: `scripts/build-ark.sh stage1..stage6` (status line every 30 s; Ctrl-C is safe; log in build/ark-<stage>.log).
Options: `CHROMO_JOBS=3` (fewer parallel compiles if Android kills the session), `CHROMO_OPT=0..3`.

Use:

    export PATH=$HOME/Chromo/build:$PATH
    chromo --version | doctor | runtime-info
    chromo inspect app.hap
    es2abc --output out.abc tests/js/hello.js && chromo run-bytecode out.abc
    pandasm tests/bytecode/hello.pa out.abc && chromo run-bytecode out.abc
