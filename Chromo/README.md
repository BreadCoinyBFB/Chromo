# Chromo
HarmonyOS Stage-model HAP emulator hosted in Termux (ARM64). Native C++/CMake; the real OpenHarmony ArkCompiler runtime
(no substitute interpreter, no Node.js for execution). Not an Android app.

## M1 status (native Ark runtime foundation)
Built and verified on a Redmi Pad 2 in Termux: `ark_js_vm` (engine), `pandasm`, `es2abc` from the pinned OpenHarmony-v6.1-Release
sources; JavaScript compiled by es2abc and hand-assembled bytecode both run through `chromo run-bytecode` with correct output.
M1 now includes real-package HAP inspection, embedded ABC header/version analysis, ELF dynamic dependency inspection, and a HAP resource inventory (`chromo resources <app.hap>`). The owner has supplied a real Stage-model HAP inspection baseline; rerun the enhanced analyzer on-device to record its ABC/ELF results. Not yet done: ArkTS via ets-loader and HAP execution (later milestone). See docs/compatibility-and-results.md.

Docs: docs/INSTALL-TERMUX.md, docs/dependency-report.md, docs/compatibility-and-results.md, docs/bionic-adaptations.md.
Commands: `--version`, `doctor`, `runtime-info`, `inspect <app.hap>`, `resources <app.hap>`, `run-bytecode <file.abc>`, and `vnc inspect|demo|serve` for the native UI VNC frontend. Full HAP application execution remains future work.


### Resource lookup (M1)

After `chromo resources app.hap` validates and decodes `resources.index`,
look up a resource by ID and optional qualifier:

```sh
chromo resolve app.hap 0x0200000B
chromo resolve app.hap 0x0200000B dark
```

The resolver prefers an exact qualifier match and otherwise uses the resource's
`default` value. It does not yet extract HAP files or launch the application.

## M2.5 — Native Library Registry

The HAP loader now builds a package-local native-library registry from ELF
metadata. It classifies packaged, OpenHarmony-system, known platform-system,
and unresolved `DT_NEEDED` dependencies, and checks ELF architecture against
recognized ABI directories. This is inspection only; native libraries are not
loaded or executed. See `docs/M2.5-NATIVE-LIBRARY-REGISTRY.md`.

## M2.6 — Application Initialization

M2.6 assembles a non-executing application context from the HAP metadata, validated ABC candidates, decoded resource index, and native dependency registry. It reports initialization warnings/blockers and a launch-plan summary. It does not resolve ABC symbols, load native libraries, or launch the application. See [docs/M2.6-APPLICATION-INITIALIZATION.md](docs/M2.6-APPLICATION-INITIALIZATION.md).

## M2.7 — Real HAP Acceptance

Use `chromo accept app.hap` to evaluate ZIP validation, Stage metadata, ABC discovery, resource integration, native-library registry, and application initialization. Add `--report acceptance.json` to write a machine-readable report. Acceptance is package-readiness validation only: HAP execution and native-library loading remain disabled. See [docs/M2.7-HAP-ACCEPTANCE.md](docs/M2.7-HAP-ACCEPTANCE.md).


## M4.2 — Drawing Primitives

See [M4.2 drawing primitives](docs/M4.2-DRAWING-PRIMITIVES.md) for clipped lines and rectangles, circle rasterization, and RGBA source-over blending on the native in-memory framebuffer.

## Current UI milestone: M4.5

Chromo includes native framebuffer UI components, nested Row/Column layouts, rounded corners, configurable border thickness, alignment, and reusable `UiStyle` values. See [M4.5 documentation](docs/M4.5-UI-STYLING-REFINEMENT.md) and run `chromo api ui inspect` / `chromo api ui demo`. This is not ArkUI or VNC integration.

## Current UI milestone: M4.6

M4.6 adds native pointer MOVE/DOWN/UP/LEAVE events, nested button hit-testing,
hover/pressed states, and click dispatch on matching press/release targets.
Run `chromo api ui input inspect` and `chromo api ui input demo`. This is a
synthetic pointer API foundation; hardware input, ArkTS/ArkUI and VNC are not
connected yet. See [M4.6 documentation](docs/M4.6-UI-INPUT-INTERACTION.md).

## Current UI milestone: M4.6

M4.6 adds native pointer MOVE/DOWN/UP/LEAVE events, nested button hit-testing,
hover/pressed states, and click dispatch on matching press/release targets.
Run `chromo api ui input inspect` and `chromo api ui input demo`. This is a
synthetic pointer API foundation; hardware input, ArkTS/ArkUI and VNC are not
connected yet. See [M4.6 documentation](docs/M4.6-UI-INPUT-INTERACTION.md).


## Current UI milestone: M4.8

M4.8 adds a native TextField node and bounded editable UTF-8 text state with insertion, cursor movement, Backspace, and Delete. Run `chromo api ui text inspect` and `chromo api ui text demo`. Input is synthetic; physical keyboard input, ArkTS/ArkUI, and VNC are not connected. See [M4.8 documentation](docs/M4.8-UI-TEXT-INPUT.md).

## Current UI milestone: M4.12

M4.12 adds a bounded FIFO native UI event queue and caller-driven frame pump with invalidation coalescing, render-on-request, overflow rejection, and shutdown handling. Run `chromo api ui loop inspect` and `chromo api ui loop demo`. This is not a background event loop, physical input integration, ArkTS/ArkUI execution, compositor, or VNC output. See `docs/M4.12-UI-EVENT-LOOP-FRAME-SCHEDULER.md`.

## M4.14 — UI Integration & Stability
M4.14 integrates the native UI application, runtime, event loop, and framebuffer. It adds validated viewport resizing with a scheduled redraw, retains coalesced invalidations and clean-frame skipping, and verifies independent application instances. The pipeline remains caller-driven and does not add ArkTS execution, an OS compositor, physical input, background threads, or VNC transport.

## M4.15 — Final Acceptance & Release Checkpoint
M4.15 adds a single release-gate command that runs nine native UI subsystem demonstrations in sequence and fails immediately if any subsystem fails. Run `chromo api ui acceptance inspect` and `chromo api ui acceptance demo`, then run the complete regression suite. M4 is the native UI foundation; ArkTS/ArkUI execution, OS compositor integration, physical input, and VNC transport remain outside its scope. VNC integration begins in M5. See `docs/M4.15-FINAL-ACCEPTANCE.md`.

## M5.1 — VNC Protocol Foundation

Chromo now includes an RFB 3.8 VNC server for streaming its native framebuffer. Run `chromo vnc inspect`, `chromo vnc demo`, or `chromo vnc serve [port]` (default 5901, loopback only). Connect a VNC viewer on the same device to `127.0.0.1:5901`. M5.1 supports the None security type and Raw framebuffer updates. M5.2 adds remote keyboard and pointer dispatch into the native UI. This is Chromo's native UI, not a running HAP/ArkUI app.


## M5.1.1 — RealVNC protocol compatibility

M5.1.1 improves RFB version negotiation for 3.3, 3.7, and 3.8 clients. See `docs/M5.1.1-REALVNC-PROTOCOL-COMPATIBILITY.md`.


## M5.1.2 — RFB handshake correction and diagnostics

M5.1.2 fixes the RFB 3.7 `None`-security handshake (no SecurityResult is sent for 3.7; RFB 3.8 still receives its required SecurityResult) and reports the negotiated client version plus the exact stage of a failed connection. See `docs/M5.1.2-RFB-HANDSHAKE-DIAGNOSTICS.md`. Synthetic TCP smoke tests passed for RFB 3.3, 3.7, and 3.8 through a full framebuffer update; RealVNC on-device compatibility still needs confirmation.


## M5.1.3 — Client pixel formats and requested rectangles

M5.1.3 now honors the client's SetPixelFormat message for true-colour 8-, 16-, and 32-bit formats (including RGB565), encodes pixel bytes using the requested byte order, and sends only the framebuffer rectangle requested by the client. This addresses a gap in M5.1.2: the server previously ignored SetPixelFormat and always emitted a full 32-bit frame. Synthetic tests cover RGB565 and partial rectangles; RealVNC on-device confirmation is still required. See `docs/M5.1.3-CLIENT-PIXEL-FORMAT.md`.


## M5.2 — Remote input dispatch

M5.2 adds RFB keyboard and pointer event parsing and dispatch into Chromo native UI focus, activation, and hit-testing handlers. Supported keyboard navigation is Tab, Shift+Tab, Enter, Space, and Escape; pointer movement and left-button press/release are supported. Printable text entry and full HAP/ArkUI input remain out of scope. See `docs/M5.2-REMOTE-INPUT-DISPATCH.md`.

## M5.3 — Live Framebuffer Updates

M5.3 adds RFB incremental framebuffer requests, per-client pixel snapshots, empty updates for unchanged frames, and coalesced dirty-rectangle transmission for changed pixels. Remote pointer press/release now changes the native demo button appearance and schedules a native frame pump, so the next incremental request displays the interaction. Updates remain client-request-driven according to RFB; Chromo does not send unsolicited updates or add a background timer thread. See `docs/M5.3-LIVE-FRAMEBUFFER-UPDATES.md`.


## M5.4 — VNC Stability and Integration

M5.4 hardens the loopback VNC server for repeated sessions and interrupted input. Accepted sockets enable TCP no-delay and keepalive, and framebuffer sends have a bounded timeout without imposing an idle receive timeout on interactive viewers. The listener queues short reconnect bursts while continuing to serve one active client at a time. Pixel formats and framebuffer requests are validated, explicitly advertised encoding lists must include Raw, and a held left pointer button is released when a client disconnects. Per-client incremental framebuffer snapshots are reset on reconnect. Security remains None authentication on loopback only; concurrent clients, TLS, non-Raw encodings, and HAP/ArkUI execution are not included. See [M5.4 documentation](docs/M5.4-VNC-STABILITY-INTEGRATION.md).

## M5.5 — Final VNC Acceptance

M5.5 adds a single release-gate script for the complete M5 VNC path. Run `tests/m5_acceptance.sh ./build-m5.5.0/chromo` after a clean Release build. It checks the VNC capability report, synthetic RFB protocol and lifecycle behavior, the complete regression suite, and documented loopback/security boundaries. Host acceptance does not replace the final RealVNC test on the target Termux device. See `docs/M5.5-FINAL-ACCEPTANCE.md`.


## M6.1 — HAP Inspection CLI

M6.1 exposes the existing static HAP inspector through the namespaced command
`chromo hap inspect application.hap`; the legacy `chromo inspect` alias remains
supported. It reports ZIP/HAP structure, JSON/JSON5 module metadata, embedded
ABC headers and toolchain compatibility when discoverable, native ELF
architecture and dependencies, resources, warnings, and unsupported findings.
This milestone is inspection only: it does not execute ABC, launch an Ability,
load native libraries, or render ArkUI. Build with `./build-m6.1.sh`. See
`docs/M6.1-HAP-INSPECTION.md`.


## M6.3 — ABC Compatibility Intelligence

M6.3 introduced the initial `chromo abc inspect file.abc` with a version tuple, payload sizing, explicit structural-depth boundaries, and a conservative compatibility verdict. It validates the Panda ABC magic and
20-byte header prefix, checks declared versus actual file size, reports the four-byte
ABC version and checksum field, and compares the version only against the
minimum/maximum range reported by the locally available `es2abc` tool. If the
toolchain range is unavailable, compatibility remains UNKNOWN; Chromo does not
guess. The checksum field is displayed but not verified because this milestone
does not implement or claim the format's checksum algorithm. A matching
toolchain range is not a guarantee that a VM can execute the file. Build with
`./build-m6.3.sh` (historical M6.3 build).


## M6.4 — ABC Structural Analysis (consolidated release)

M6.4 is the consolidated release of the M6.4 work. The ArkTS v12+ region-layout correction previously shipped as the M6.4.1 hotfix is included directly in this release; there is no separate M6.4.1 source tree or parallel project directory.

The inspector validates the 60-byte Panda ABC header, magic, declared file size, foreign-region bounds, global class and line-number indexes, the region-index table, region ordering/non-overlap, and active per-region index-table bounds. It selects the region layout from the ABC version: legacy files use class/method/field/proto indexes, while ArkTS v12+ files use class and combined method/string/literal indexes. Reserved fields in the modern layout are ignored rather than misread as counts.

The command reports the selected layout and its structural findings. It does not decode class, method, string, literal, or instruction records; verify the checksum algorithm; establish runtime compatibility; or execute ABC code. Compatibility and execution readiness remain separate questions.

Build with `./build-m6.4.sh`; inspect with `./build-m6.4/chromo abc inspect path/to/modules.abc`. The synthetic regression suite is supplementary: testing against a real ABC file on Termux is required for device-level confirmation.



## M6.5 — ABC Structural Decoder

M6.5 adds bounded class-name decoding from the ABC global class index, using the Panda ULEB128/MUTF-8 string representation. Use `./build-m6.5.sh`, then `./build-m6.5/chromo abc structure <file.abc>` or `abc classes <file.abc>`. This milestone does not decode methods, fields, literal arrays, code or instructions and does not execute ABC files.


## M6.6 — ABC Class Metadata Prefix

M6.6 adds bounded decoding of class-record header prefixes: class name, raw class-link/reserved slot, access flags, field count, and method count. Run `./build-m6.6.sh` and use `./build-m6.6/chromo abc class-metadata <file.abc>`. Tagged class data and individual field/method records remain opaque; this does not execute or verify ABC bytecode. See `docs/M6.6-ABC-CLASS-METADATA.md`.


## M6.7 ABC Field & Method Inspection

Build with `./build-m6.7.sh`. Inspect local class field and method record headers with `chromo abc members <file.abc>`. This milestone is structural inspection only; it does not resolve every index, decode method bytecode, or execute Ark code. See `docs/M6.7-ABC-FIELD-METHOD-DECODER.md`.


## M6.9 — ABC Bytecode Window Inspection

M6.9 adds `chromo abc bytecode-window <file.abc> <offset> <length>` for bounded raw inspection of a known bytecode region. It prints the byte window and groups the documented `0xfd`, `0xfe`, and `0xfc` prefix bytes with the following byte when available. This is a byte-level inspection foundation, **not** a disassembler: instruction boundaries, operands, mnemonics, method code-item discovery, branch targets, verification, and execution are not implemented. See `docs/M6.9-ABC-BYTECODE-WINDOW-INSPECTOR.md`.


## M6.11 — Unified ABC Inspection Report

M6.11 adds `chromo abc report <file.abc>`, a consolidated static report; `chromo abc crossrefs <file.abc>` remains available as an alias to the same validated report, preserving the M6.10 command entry point. combining header/version and index-layout information, class-name decoding, class metadata, field/method record summaries, and bounded cross-reference checks. Cross-reference checks include class-index name ordering/uniqueness, region ClassRegionIndex FieldType decoding (primitive codes versus masked class offsets), and region entity-offset targets. For ArkTS v12+, the combined method/string/literal index is validated as region-bounded offsets without guessing each entry's semantic kind.

The report is intentionally conservative: literal arrays still require an explicit known offset (`abc literals`), bytecode remains raw-window inspection (`abc bytecode-window`), checksum verification is not claimed, and neither runtime compatibility nor execution readiness is established. Build with `./build-m6.11.sh`; run `./build-m6.11/chromo abc report path/to/modules.abc`.


## M6.12 — Final ABC Acceptance & Release Checkpoint

M6.12 closes M6 with a single release gate. Build and run the complete host acceptance suite with `./build-m6.12.sh`, or rerun it using `tests/m6_acceptance.sh ./build-m6.12/chromo`. The gate runs the complete regression suite, smoke-tests the unified ABC report and the retained `abc crossrefs` command against a minimal Panda ABC v12 fixture, and verifies that runtime compatibility and execution readiness remain explicitly NOT ESTABLISHED. A host PASS is not a Termux/device PASS and does not establish HAP execution. See `docs/M6.12-FINAL-ABC-ACCEPTANCE.md`.

## M7.1 — Ark Runtime Architecture

M7.1 introduces a standalone runtime state/configuration model, typed runtime
errors, execution-context metadata, initialization/shutdown transitions, and
`chromo runtime inspect|demo`. This is architecture only: no Ark bytecode is
decoded or executed, context creation does not allocate VM registers, and the
execution-step/heap/call-depth settings are not yet enforced. The existing
external `ark_js_vm` process bridge remains separate. Build with
`./build-m7.1.sh`; see `docs/M7.1-RUNTIME-ARCHITECTURE.md`.

## M7.2 — ABC Code Item Discovery

M7.2 extracts method `CODE` tagged-value offsets, locates bounded Code item headers, and reports register/argument counts, instruction byte lengths, and try-block counts. The new command is `chromo abc code-items <file.abc>`. Instruction bytes and try-block payloads remain opaque; this milestone does not disassemble, validate opcodes, or execute bytecode. Build and run the complete host acceptance gate with `./build-m7.2.sh`. See [M7.2 documentation](docs/M7.2-ABC-CODE-ITEM-DISCOVERY.md).

## M7.3 — ABC Bytecode Decoder

M7.3 adds `chromo abc decode <file.abc> <offset> <length>`, a bounded decoder for a documented subset of Ark/Panda bytecode. Unknown opcodes, unsupported prefix forms, and truncated operands are rejected rather than assigned guessed lengths. This milestone decodes instructions only; it does not validate control flow or execute bytecode. See `docs/M7.3-ABC-BYTECODE-DECODER.md`.


## M7.4 — ABC Bytecode Validator

M7.4 adds `chromo abc validate <file.abc> <offset> <length> <num_vregs>`. It checks non-empty bounded instruction windows, complete decoding through the M7.3 supported subset, instruction boundaries, and decoded register operands against the supplied virtual-register count. Unsupported instructions are rejected. Branch targets are explicitly not checked because branch opcodes are not yet supported by the decoder; this is not a full ABC verifier or execution engine. Build and run host acceptance with `./build-m7.4.sh`. See [M7.4 documentation](docs/M7.4-ABC-BYTECODE-VALIDATOR.md).

## M7.5 — Ark Virtual Machine Core

M7.5 adds the initial VM lifecycle and frame substrate through `chromo runtime vm inspect|demo`. It provides bounded frame allocation, zero-initialized 64-bit register slots, register read/write bounds checks, accumulator storage, and execution-step budget accounting. Opcode dispatch and bytecode execution are deliberately not implemented yet; primitive instruction semantics begin in M7.6. Build and run acceptance with `./build-m7.5.sh`. See [M7.5 documentation](docs/M7.5-ARK-VIRTUAL-MACHINE-CORE.md).

## M7.6 — Primitive Ark Bytecode Execution

M7.6 installs the first bounded instruction handlers in the internal Ark VM. Run a decoded method window with `chromo runtime vm run <file.abc> <offset> <length> <num_vregs> [max_steps]`. The implemented linear subset includes undefined/null/boolean loads, `ldai`, register loads/stores and moves, integer arithmetic, integer comparisons, bitwise/shift operations, `nop`, `return`, and `returnundefined`. Arithmetic is deliberately restricted to tagged integer values; overflow, division by zero, invalid shift counts, unsupported opcodes, and exhausted step budgets are rejected. Floating-point instructions are decoded but not executed. Branches, object allocation, strings, method calls, exceptions, and full ArkTS semantics are not implemented. Build and run `./build-m7.6.sh`; see [M7.6 execution scope](docs/M7.6-PRIMITIVE-BYTECODE-EXECUTION.md).


## M7.7 — Ark Bytecode Control Flow

M7.7 adds bounded control-flow execution to the internal Ark VM. The decoder recognizes the supported relative branch forms `jmp` (8/16/32-bit), `jeqz` (8/16/32-bit), and `jnez` (8/16/32-bit). Branch targets are validated to land on decoded instruction boundaries inside the current method. The VM dispatches branches by instruction address, supports backward jumps/loops, and enforces the existing execution-step budget. Conditional branches currently accept integer and boolean accumulator values; null, undefined, objects, and doubles remain unsupported. This is a deliberately limited control-flow subset, not a complete Ark verifier or HarmonyOS application runtime. Build with `./build-m7.7.sh`; see [M7.7 control-flow documentation](docs/M7.7-ARK-BYTECODE-CONTROL-FLOW.md).


## M7.8 — Method Invocation Foundation

M7.8 adds a bounded VM-level `invokeMethod` API for explicit method descriptors, argument-count validation, frame allocation, argument marshalling, execution, and return-value propagation. Run `./build-m7.8/chromo runtime vm invoke-demo`. This is an internal invocation foundation only: Ark call opcodes, method-ID resolution from ABC/HAP, the Ark FunctionObject/NewTarget/this ABI, nested bytecode calls, and recursion are not implemented. See [M7.8 documentation](docs/M7.8-METHOD-INVOCATION.md).


## M7.9 — Runtime Data Model Foundation

M7.9 adds a bounded VM heap with tagged object references, object identity, class IDs, named properties, fixed-length arrays, and array element access. Missing object properties produce `undefined`. Invalid references, wrong object/array kinds, and out-of-bounds array indexes are rejected. Heap object, property, and array capacities are configurable. Strings, prototype chains, property descriptors/accessors, garbage collection, weak references, and Ark's production object layout are not implemented. Run `./build-m7.9/chromo runtime vm data-demo`. This is a Chromo runtime data-model foundation, not a complete Ark object model.

## M7.10 — Strings & Constants

Adds VM-owned UTF-8 string values with bounded allocation, stable per-VM handles,
string retrieval, equality, empty-string support, malformed UTF-8 rejection, and
invalid-handle checks. Run `chromo runtime vm string-demo`.

Scope boundary: this milestone does not yet resolve ABC string-table offsets into
runtime values, implement Ark-specific MUTF-8 decoding, garbage collection, or the
full ArkTS string operation set.


## M7.11 — Runtime Integration

M7.11 adds `chromo runtime vm integration-demo`, joining the ArkRuntime context lifecycle with the ArkVirtualMachine, VM strings, object/array references, and bounded synthetic instruction execution. See `docs/M7.11-RUNTIME-INTEGRATION.md`. This is not execution of a method extracted from a HAP.


## M7.12 — Consolidated Runtime Foundations Acceptance

M7.12 is the M7 release gate. Run `./build-m7.12.sh` to build and recheck M7.1–M7.11. This accepts the bounded runtime foundation only; actual method execution from `applications.hap` is explicitly not claimed. See `docs/M7.12-FINAL-ACCEPTANCE.md`.

## M8.1 — Ark Opcode Expansion I

M8.1 adds execution support for the decoded `createemptyobject` (`0x04`) opcode.
The VM allocates a bounded heap object, returns its tagged reference in the
accumulator, preserves that reference through `sta`/`lda`, and returns it from
the method. Run `chromo runtime vm opcode-demo`. This is the first narrow opcode
expansion, not full Ark object construction or HAP application compatibility.
See [M8.1 documentation](docs/M8.1-OPCODE-EXPANSION-I.md).

## M8.2 — Unary Integer Opcodes

M8.2 adds bounded signed-integer execution and decoding for `neg` (0x1f),
`not` (0x20), `inc` (0x21), and `dec` (0x22), including overflow rejection.
Run `chromo runtime vm unary-demo`. See `docs/M8.2-UNARY-OPCODES.md`.

## M8.3 — Boolean and Strict Comparison Opcodes

M8.3 adds `istrue` (0x23), `isfalse` (0x24), and tagged-subset
`strictnoteq` (0x27). Run `chromo runtime vm comparison-demo`.
The combined build and acceptance gate is `./build-m8.3.sh`; it validates
M8.1 regression, M8.2, and M8.3 together. See
`docs/M8.3-COMPARISON-OPCODES.md`.


## M8.4–M8.5 — Branch Engine II and Ark Calls

M8.4 verifies signed 8/16/32-bit branch execution and instruction-boundary enforcement for the supported `jmp`, `jeqz`, and `jnez` forms. M8.5 adds a bounded internal method registry and decoding/execution for `definefunc`, `callarg0`, `callarg1`, `callargs2`, `callargs3`, and `callrange`. Run `./build-m8.5.sh` for the combined M8.1–M8.5 acceptance suite. The call profile is not the full Ark FunctionObject/`this`/constructor ABI and does not establish execution of methods extracted from a real HAP.

## M8.6–M8.7 — Method Resolution and Bounded Call ABI

M8.6 adds deterministic method-table resolution by nonzero method ID, exact argument-count matching, missing-method rejection, duplicate-registration rejection, and `definefunc` integration with the resolver. M8.7 formalizes Chromo's current internal argument layout: explicit arguments are transferred in order into the final N virtual registers of the callee frame; tagged Boolean, String, and Object values are preserved, invalid reference handles are rejected, and the callee's tagged return value is propagated to the caller accumulator. This is a Chromo-defined bounded calling convention, **not** a claim of complete ArkTS/Ark ABI compatibility (including `this`, `newTarget`, closures, constructors, or full FunctionObject semantics), and does not prove real HAP method execution. Run `./build-m8.7.sh` for combined M8.1–M8.7 acceptance.

## M8.8–M8.9 — Exception Foundations and Runtime Compatibility

M8.8 adds a bounded exception-handler registry keyed by method ID and protected bytecode offset range. Dispatch selects the narrowest matching registered range, retains the tagged exception payload, reports unhandled ranges, and supports explicit clearing of pending exception state. This is exception metadata/state groundwork only: it does not decode ABC TryBlock tables, implement an Ark throw opcode, perform automatic stack unwinding, or claim complete try/catch execution.

M8.9 adds a runtime-profile compatibility check over decoded instructions. It reports supported instruction counts and per-instruction unsupported/prefixed opcode diagnostics. The profile is deliberately limited to the handlers implemented by this Chromo VM build; it is not a declaration of full Ark or HarmonyOS compatibility. Run `./build-m8.9.sh` for the complete M8.1–M8.9 regression and acceptance suite.

## M8.10 — ABC Method Execution

M8.10 connects ABC structure/member/code-item discovery to the native bounded Chromo VM. Use `chromo abc run-method <file.abc> <class-name> <method-name>` to select an unambiguous method with code, validate its instruction window against its declared register count, create a VM frame, and execute the supported instruction subset. This initial profile admits zero-argument methods only. It does not yet decode complete TryBlock payloads, resolve cross-ABC calls, implement the full ArkTS ABI, or launch a HAP application. Unsupported instructions are rejected by the VM rather than delegated silently.

## M8.12 — Final Runtime Acceptance

M8.12 is the final acceptance gate for the M8 runtime-foundations series. It does
not add a new bytecode feature. It freezes the M8.1–M8.11 bounded implementation
behind a single reproducible build and acceptance command:

```sh
chmod +x build-m8.12.sh
./build-m8.12.sh
```

The gate runs the existing regression suite and the complete M8 acceptance chain,
then checks version identity, ABC/HAP method command exposure, and deterministic
rejection of malformed HAP input. Passing this gate does not establish full ArkTS,
Ark ABI, HarmonyOS API, Ability lifecycle, ArkUI, or arbitrary HAP compatibility.
Actual device execution must be verified separately on the target Termux device.

## M9.1–M9.3 — Object Model Foundations, Class Metadata, and Instance Creation

The M9.1–M9.3 batch adds a bounded native VM class registry and class-backed instances.

- `registerClass` validates nonzero class IDs, names, unique field names, and field-count limits.
- `resolveClass` resolves registered class metadata by ID.
- `createInstance` allocates a managed object and initializes declared fields from class defaults.
- `getField` and `setField` enforce declared-field membership and managed object references.
- `isInstanceOf` checks exact registered class identity (inheritance is intentionally deferred to M9.8).
- `runtime vm object-model-demo` runs the combined M9.1–M9.3 demonstration.

This is a bounded internal runtime model. It is not yet a complete ArkTS object model, and ABC class metadata ingestion is deferred to M9.11.

Build and test with `./build-m9.3.sh`.


## M9.4–M9.6: Field and Property Engine

The M9.4–M9.6 batch adds deterministic class field layouts, per-instance tagged field slots, declared-field access, and bounded dynamic own-property operations. Run `./build-m9.6.sh` for the full regression suite and milestone acceptance. See `docs/M9.4-M9.6-FIELD-PROPERTY-ENGINE.md` for scope and limitations.

## M9.7–M9.9 — Static Fields, Inheritance and Runtime Types

M9.7 adds class-local static field storage with bounded read/write validation. M9.8 adds single-parent inheritance with deterministic inherited instance-field slots and rejects shadowing duplicate field names. M9.9 makes runtime instance checks ancestor-aware. This is a bounded class/type foundation, not full ArkTS semantics; interfaces, mixins, prototypes, decorators, generics, and complete ABC class metadata integration remain future work. Build and run the complete regression gate with `./build-m9.9.sh`; run the synthetic class demo with `./build-m9.9/chromo runtime vm object-model-demo`.

## M9.10–M9.12 — Object Methods, ABC Metadata and Final Acceptance

M9.10 adds bounded instance-method dispatch with explicit receiver binding and owner-class ancestry validation. M9.11 connects validated ABC class/member records to the native class registry, preserving local class names, field declarations and method names without guessing at incomplete inheritance/prototype metadata or claiming extracted method execution. Run `chromo runtime vm abc-class-demo <file.abc>` to exercise class metadata ingestion. M9.12 is the consolidated release gate: `./build-m9.12.sh`. This accepts the bounded M9 object/type foundation, not full ArkTS or arbitrary HAP execution.

## M10.4–M10.6 — Native API Bindings, Invocation and Application Context

M10.4 adds explicit native-handler binding to registered API descriptors. M10.5 adds bounded invocation with argument-count checks, structured results, and safe failure diagnostics. M10.6 adds an explicit per-application context carrying bundle/module identity, host-platform metadata, and declared capabilities. Run `chromo api m10-inspect` and `chromo api m10-demo`. The demo invokes a local in-process integer-add test handler and returns 42; it does not call a HarmonyOS system service, execute ArkTS imports, or launch a HAP. See `docs/M10.1-M10.3-API-ARCHITECTURE-REGISTRY-RESOLUTION.md` for the combined M10.1–M10.6 design.


## M10.7–M10.9: Service, Permission and Async Foundations
- Bounded service registry and availability resolution.
- Permission-gated service authorization with fail-closed behavior.
- Bounded asynchronous operation queue and event subscription/dispatch.
- Demo uses local mock adapters only; no real HarmonyOS system service or OS permission prompt is connected.
- Build and validate with `./build-m10.9.sh`.

## M10.10–M10.12: API module catalog, HAP integration and final acceptance

M10.10 adds a bounded metadata catalog for the eight registered HarmonyOS API namespaces. M10.11 adds `chromo api m10-hap <package.hap>` to connect the existing HAP loader, bundle/module context and ABC inventory with the API catalog. This is package-level integration only: it does not resolve arbitrary ABC import symbols, launch an Ability, or execute a complete HarmonyOS application. M10.12 provides the final acceptance/build gate through `build-m10.12.sh`.

## M11.1-M11.3 — Application Lifecycle Foundations

M11.1 defines the bounded lifecycle architecture profile; M11.2 creates a lifecycle context from validated HAP metadata and ABC inventory; M11.3 adds a bounded application-instance manager with monotonic IDs, lookup, destruction, and reusable storage slots. Use `chromo lifecycle m11-inspect`, `chromo lifecycle m11-demo`, or `chromo lifecycle m11-hap <package.hap>`. This phase manages metadata and instance records only; it does not execute Ability code.

## M11.4-M11.6 — Ability Lifecycle Foundations

This release adds bounded Ability records, application ownership validation, an initialization state transition, and explicit start-entry adapter registration/invocation. The start adapter is an in-process compatibility/test hook; it does not execute ArkTS/ABC Ability code or call HarmonyOS services. Build and validate with `./build-m11.6.sh`.

## M11.7-M11.9 — Lifecycle transitions

The lifecycle manager now supports foreground/background, pause/resume with
state restoration, stop, and bounded per-Ability callback dispatch. Run
`./build-m11.9.sh` for the clean build and regression gate, or
`build-m11.9/chromo lifecycle m11-transition-demo` for the synthetic transition
scenario. This remains an in-process lifecycle model, not a native HarmonyOS
OS lifecycle bridge or ArkTS executor.

## M11.10–M11.12 — API, service and HAP lifecycle integration

The M11.10 integration connects an application identity to the M10 API service registry, checks declared runtime permissions, and gates service access on the owning Ability lifecycle state. It also connects lifecycle state events to the bounded async queue and event bus. M11.11 adds a HAP-to-lifecycle pipeline: validated package metadata, application context, main Ability declaration/initialization, and a bounded host lifecycle adapter through startup, foreground, background, stop and application destruction. M11.12 provides the final acceptance and regression gate.

The HAP lifecycle adapter is a local test adapter. This milestone does not execute arbitrary ArkTS/ABC entry points, call actual HarmonyOS OS services, or provide native Ability lifecycle callbacks.

Run `./build-m11.12.sh` for a clean build, M11 acceptance, prior milestone gates and the full regression suite. The canonical project directory remains `~/Chromo`.

## M12.1-M12.3 — ArkUI compatibility foundations

Introduces a bounded ArkUI component descriptor registry and retained component tree. Built-in component types are Column, Row, Text, Button, Image, and TextInput. The tree enforces one root, valid parent/container relationships, stable node IDs, a 256-node limit, and depth limit of 32. This is component metadata/tree infrastructure; ArkTS decorators/imports and native ArkUI rendering are not yet implemented.

Build and validate with `./build-m12.3.sh`; run `build-m12.3/chromo arkui m12-demo` for the focused demonstration.

## M12.4–M12.6: Layout and rendering foundations

Adds bounded deterministic layout calculation, min/max viewport constraints, and an in-memory render-command list for retained ArkUI component trees. This is not yet a GPU/native display backend or full ArkUI/ArkTS implementation. Run `./build-m12.6.sh` for the acceptance and regression suite.

## M12.7–M12.9 — UI Event, State and Interaction Foundations

M12.7 adds a bounded pointer/keyboard event queue and layout-based hit testing. M12.8 adds a bounded per-component state store with revision tracking. M12.9 connects pointer press/release, focus, Enter-key activation and component state updates. Run `chromo arkui m12-interaction-demo` and `tests/m12.9_acceptance.sh`. This remains an in-process deterministic model; VNC/framebuffer input, OS event-loop integration and ArkTS event handlers are not yet connected.

## M12.10–M12.12 — ArkUI runtime integration

The final M12 batch integrates component trees, layout, state, events and retained render-command generation, and adds a bounded ABC method-metadata-to-component binding catalog. It does not execute bound ABC callbacks or provide a GPU/framebuffer/VNC renderer.

## M13.1–M13.3 — HAP execution foundations

The first M13 batch adds `hap m13-plan <app.hap>` for validated HAP/ABC inventory and conservative entry-method hints, plus `hap m13-run <app.hap> <module.abc> <class> <method>` for explicitly selected bounded method execution. Entry hints are not definitive launch resolution; zero-argument and supported-opcode constraints remain. This does not yet launch a full Ability or render a HAP UI in VNC.

## M13.4–M13.6: HAP execution context, invocation and ArkUI callback adapter

M13.4 validates and initializes a metadata-only HAP execution context. M13.5 resolves and invokes an explicitly selected, zero-argument code-bearing ABC method through the bounded internal VM. M13.6 binds an explicitly selected method to a controlled ArkUI Button adapter and invokes it after synthetic pointer activation. These are method-level execution foundations; they do not yet decode the app's real ArkTS callback wiring, provide the full ArkTS ABI, launch an Ability, or render to VNC. See `docs/M13.4-M13.6-EXECUTION-CONTEXT-INVOCATION-CALLBACKS.md`.

## M13.7–M13.9: application state, API and Ability lifecycle

The third M13 batch connects HAP identity to ArkUI application state, demonstrates bounded API descriptor resolution/native adapter invocation, and binds an explicitly selected zero-argument ABC method as an Ability start handler before exercising lifecycle transitions. These are bounded in-process compatibility foundations, not a complete HarmonyOS service/Ability runtime or VNC app display.

## M13.10–M13.12 — HAP-to-Framebuffer Pipeline

M13.10 composes a bounded Chromo framebuffer shell using validated HAP identity. M13.11 adds an explicit, guarded zero-argument ABC method execution path followed by framebuffer composition. M13.12 adds final package/framebuffer acceptance and regression checks. See `docs/M13.10-M13.12-HAP-TO-FRAMEBUFFER-PIPELINE.md`.

**Boundary:** this is not yet the original application's ArkUI rendering and is not yet connected to VNC streaming. The VNC server continues to show its native demo UI.

## M14.1–M14.3 — HAP VNC Session Bridge

M14.1–M14.3 add `vnc serve-hap <app.hap> [port]`. The command validates a HAP package, composes a bounded UI session from its bundle/module/entry metadata, and streams that metadata shell through the existing loopback RFB server. The session accepts native UI pointer/keyboard input. This is the first HAP-specific VNC presentation bridge, not the original application's ArkUI screen: original ArkUI reconstruction, ABC callback routing from remote input, and full HarmonyOS service compatibility remain future work.

## One-command native Ark + Chromo build (Termux/aarch64)

Install the build dependencies once with `scripts/termux-setup.sh`, then run `scripts/build-chromo.sh` from the project root. The script restores the pinned OpenHarmony source repositories, generates the ISA/runtime/frontend inputs, configures one coordinated CMake build tree, and builds `chromo`, `ark_js_vm`, `pandasm`, and `es2abc` together. The default build directory is `build/` and the default parallelism is two jobs; override with `scripts/build-chromo.sh <build-dir> <jobs>`.

This removes the need to manually execute the source-generation stages. It builds the upstream Ark VM beside Chromo in the same build tree; it does not yet link the VM into Chromo or complete HarmonyOS Ability services, ArkUI framework bindings, or the original Calc_Demo HAP end-to-end path.

## M14.4–M14.6: HAP resource preview session

The HAP VNC session now builds a bounded native component preview from package metadata and default-qualified string resources, renders it to the framebuffer, and pumps the UI before VNC framebuffer updates. This remains a resource preview, not original ArkUI reconstruction or ArkTS/ABC callback execution. See `docs/M14.4-M14.6-HAP-RESOURCE-VNC-SESSION.md`.

Build and run the second batch with `./build-m14.6.sh`.

## Restarted M14.7–M14.9 direction: native HAP execution readiness

The previous M14.7–M14.9 compatibility calculator is not the target emulator architecture. The restarted batch adds `chromo hap m14-audit <app.hap>` to inventory embedded ABC code methods and compare decoded instructions against the current bounded VM opcode set. It reports unsupported opcodes and entry-name hints without assuming those hints are valid entry points. This is static compatibility analysis only: it does not yet implement the complete ArkTS calling convention, HarmonyOS framework bindings, Ability launch, or original ArkUI rendering. See `docs/M14.7-M14.9-EXECUTION-READINESS.md`.

## M14.7–M14.9 — Corrected HAP execution-through-VNC direction

The restarted third batch keeps the M14.1–M14.6 VNC frontend and advances toward genuine `Calc_Demo.hap` execution. The required pipeline is HAP/ABC loading → bounded ArkTS VM and correct call ABI → HarmonyOS API bindings → runtime-generated ArkUI tree/state → framebuffer → the existing VNC server. VNC input must reach actual HAP callbacks and produce visible state updates. A hardcoded calculator or metadata/resource preview is not an acceptable substitute.

`chromo hap m14-audit <app.hap>` remains a developer diagnostic only; it is not the M14.7–M14.9 application-launch acceptance test. See `docs/M14.7-M14.9-EXECUTION-READINESS.md` for the corrected implementation sequence and end-to-end gates. The original Calc_Demo interface must not be claimed as running until the device test proves it.
