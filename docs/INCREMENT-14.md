# Increment 14 (M14.9 still open)

## Changed
- chromo/hap/resource_index.cpp: decodes "Restool 6.x" resources.index (Calc_Demo: 56 entries).
- chromo/runtime/ark_embed.cpp: looks up lifecycle methods on the class prototype. NOT COMPILED (needs Ark headers).
- scripts/m14.9-increment-12-runtime-probe.sh: default export is `default`, ABC member `ets/modules.abc`.
- tests: new restool_v1_regression.py; export-resolution contract updated for the prototype lookup.

## Test results (x86-64 Linux host, g++, no Ark; not Termux)
- tests/run_tests.sh: 408 passed, 0 failed, 1 skipped (pinned sources absent).
- tests/m*.sh run one by one: same exit codes before and after. 22 exit 0, 45 non-zero
  (most check an older --version string; some need arguments or a real engine).
- Ark build, lifecycle execution, GUI, VNC with the real HAP: NOT RUN.

## Open
- M14.9: invokeCallableLifecycle() is never called; ark_embed destroys the VM after lookup.
  Need: construct the instance, pass it as receiver, keep the VM alive.
- M14.10: MainAbility needs @ohos:app.ability.UIAbility and, through Logger, @ohos:hilog.
  Neither is registered with Ark. Do these first.
- M14.11: ArkUI (arkui_ace_engine) is not among the pinned sources; nothing renders the app's pages.
- M14.12: not started.
- scripts/build-chromo.sh is referenced by the docs but absent from the Increment 13 archive.

## Reading num_args (inference from the es2abc calling convention)
3 implicit (function, new.target, this) + declared: onCreate(want, launchParam) = 5,
onWindowStageCreate(windowStage) = 4, others = 3. The receiver is the Ability instance.
