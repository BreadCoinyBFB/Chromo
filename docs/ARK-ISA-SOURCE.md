# Ark bytecode ISA reference used by Chromo

Chromo's current decoder increment is cross-checked against the official OpenHarmony ArkCompiler Runtime Core ISA definition:

- Repository: https://github.com/openharmony/arkcompiler_runtime_core
- ISA definition: `isa/isa.yaml`
- Relevant source metadata: `api_version_map` maps API levels 12–17 to bytecode version `12.0.6.0`.
- Fixture: `Calc_Demo.hap`, embedded `ets/modules.abc`, reports bytecode version `12.0.6.0`.

The decoder currently implements only the explicitly listed instruction encodings documented in the M14.7–M14.9 implementation status. In particular, the ISA specifies binary operations as an inline-cache immediate plus a register (the accumulator is implicit), `callthisN` as an inline-cache immediate plus receiver and N explicit argument registers, and `callruntime.isfalse` as the `0xfb 0x14` prefix/opcode pair followed by an 8-bit immediate. This reference does not mean the full ISA, runtime semantics, ArkTS ABI, HarmonyOS APIs, or application launch path are implemented. Unsupported encodings must remain rejected rather than guessed or treated as no-ops.
