# M1 HAP inspection details

`chromo inspect <package.hap>` performs static package inspection only. It does not launch the application.

## Embedded ABC files

For every `.abc` entry, Chromo extracts the archive member and validates the Ark bytecode header (magic, declared file size, and four-byte version). It asks the configured `es2abc` executable for `--bc-min-version` and `--bc-version`, then reports whether each embedded ABC version is inside that reported inclusive range.

The range is discovered at inspection time from `CHROMO_ES2ABC`, an `es2abc` executable beside Chromo, or `PATH`. If the tool is missing, either query fails, or the version strings cannot be parsed, compatibility is reported as `UNKNOWN`; Chromo does not assume compatibility.

## Native libraries

For every `.so` archive member, Chromo extracts the bytes and reads its ELF class, machine architecture, program headers, dynamic section, dynamic string table, and all `DT_NEEDED` entries. Each dependency is printed. A dependency ending in `.z.so` is identified as an OpenHarmony system-library dependency and reported as unsupported by the current host compatibility layer.

A filename such as `libc++_shared.so` is not by itself evidence that the library uses the OpenHarmony system ABI. Chromo therefore does not label a native library unsupported merely because it is located under `libs/arm64-v8a/` or has a `.so` suffix. The ELF architecture and dependencies are reported as observed. This analysis does not prove that a library can be loaded successfully on the host; ABI/API compatibility and runtime loading remain separate checks.

## Scope and limitations

- ZIP64 and encrypted ZIP archives remain unsupported.
- ELF dependency inspection currently supports little-endian ELF32 and ELF64 program-header layouts.
- The inspector does not recursively resolve dependencies or prove that required libraries are present.
- `.z.so` detection is a conservative filename-family check on actual `DT_NEEDED` strings; it is not a complete OHOS ABI detector.
- ABC version compatibility is a version-range comparison against `es2abc` output, not proof that every bytecode feature is executable by the VM.
- HAP inspection does not execute ABC, initialize abilities, load native libraries, or render ArkUI.


## Resource inventory (M1)

Use `chromo resources application.hap` to enumerate files under `resources/`,
classify common image/media/rawfile/resource-data entries, and report ZIP
central-directory uncompressed sizes and totals. When a supported RestoolV2
`resources.index` is present, Chromo also decodes its resource IDs, names, types,
qualifier configurations, and length-prefixed values. This command inventories
archive metadata; it does not extract files, verify per-entry CRCs, or launch ArkUI.
Category labels are heuristic classifications based on archive paths and file extensions.


## `resources.index` decoding

`chromo resources <app.hap>` decodes the RestoolV2 resource index when present. The parser follows the OpenHarmony `ResourceTable` layout: a 128-byte version field and three 32-bit header fields (140 bytes total), `KEYS` configuration records, an `IDSS` resource-name/type index, a `DATA` metadata block containing per-resource configuration-to-payload offsets, and the trailing length-prefixed value pool. It bounds-checks every section and offset before reading. Each resource/configuration value is reported with its resource ID, type, name, and qualifier. Malformed or unsupported indexes return exit status 3 with a diagnostic. The legacy Restool v1 layout is not decoded yet.

The layout follows the public OpenHarmony resource manager parser/data structures (`global_resmgr_standard`, `frameworks/resmgr/src/utils/hap_parser.cpp`, `frameworks/resmgr/include/res_desc.h`, and `interfaces/inner_api/include/res_common.h`). The implementation is an independent bounds-checked parser; it does not embed or link the OpenHarmony resource manager.

Current limits: this is structural decoding, not full runtime resource resolution. It does not yet resolve `$type:id` references, apply device/locale qualifier matching, decode every complex resource payload, or validate all cross-references against the ZIP file table.

## Resource resolution (M1)

Use `chromo resolve <app.hap> <resource-id> [qualifier]` to select a decoded
resource value by its 32-bit ID. IDs accept decimal or `0x`-prefixed hexadecimal.
Qualifier matching is case-insensitive and exact; if the requested qualifier is
not present for that ID, the resolver falls back to that resource's `default`
entry. If neither exists, the command returns an error. This resolves values
already decoded from `resources.index`; it does not extract package files or
execute the HAP.

Examples:

```sh
chromo resolve app.hap 0x0200000B
chromo resolve app.hap 0x0200000B dark
```


### Resolver regression coverage

The synthetic regression suite checks default selection, exact dark-mode
selection, case-insensitive qualifier matching, default fallback for an
unsupported qualifier, invalid IDs, and missing resource IDs. These tests
exercise the resolver against synthetic RestoolV2 fixtures; they do not replace
validation against independently generated HarmonyOS HAP packages.

## Resource extraction (M1.8)

Use `chromo extract <app.hap> <output-directory>` to extract every file in the
HAP ZIP while preserving its relative path. The destination is created when
needed. Existing files are never overwritten. Absolute paths, `..` traversal,
backslash paths, and entries whose resolved parent escapes the destination are
rejected. ZIP entries are decompressed using the same stored/deflate reader as
HAP inspection. ZIP64 and compression methods other than stored/deflate remain
unsupported by the ZIP reader.

Example:

```sh
chromo extract app.hap ./app-extracted
```

Extraction is package-file extraction only; it does not install or execute the
HAP, interpret Ark bytecode, or resolve runtime permissions.


## HAP-to-Ark bytecode bridge (M1.9)

`chromo run-hap-abc <app.hap> <entry.abc>` selects one exact `.abc` ZIP member, reads and validates its ABC header, writes the bytes to a uniquely-created temporary `entry.abc` file inside a private temporary directory, and passes that file to the configured `ark_js_vm` using the existing Chromo process bridge. The `.abc` suffix is required by the Ark VM command-line parser. The temporary file is removed after execution. The archive member path must be relative and end in `.abc`.

The member must be selected explicitly because a HAP can contain multiple ABC files and this milestone does not infer the application's entry module or ability lifecycle. This command executes bytecode only; it does not initialize Stage abilities, provide OpenHarmony system services, load HAP native libraries, construct ArkUI, or render the application. A successful VM exit proves only that the selected bytecode ran under the configured Ark runtime. The VM must match the ABC version and be runnable on the host.

Example:

```sh
chromo inspect app.hap
chromo run-hap-abc app.hap ets/modules.abc
```

The command uses a temporary extracted ABC rather than modifying the HAP or the user's extracted resource directory. ZIP64 and unsupported ZIP compression methods remain subject to the ZIP reader's existing limitations.

### HAP entry metadata and standalone ABC execution

`chromo inspect` reports the module `compileMode`, the ability matching
`module.mainElement`, and that ability's `srcEntry` when present. These fields
identify the declared Stage-model source entry; they are not themselves an Ark
bytecode record/function name.

`run-hap-abc` remains a low-level bridge for ABC files that are independently
runnable by `ark_js_vm`. A packaged ES-module HAP payload may not define the
VM's default `_GLOBAL::func_main_0` entry. Chromo now detects that exact VM
failure and explains that application launch needs module/ability loading and
OpenHarmony runtime services. It deliberately does not guess an entry-point
function from `srcEntry` or claim that renaming the entry point launches a HAP.


## M2.1 package loading

`chromo load <app.hap>` opens a HAP as a package, validates ZIP member paths and duplicate names, requires supported module metadata, and produces an in-memory package summary. It reports file counts and uncompressed size without extracting files. This command does not launch an Ability or execute application bytecode.

The package boundary rejects absolute paths, drive-qualified paths, backslashes, dot components, parent-directory traversal, duplicate members, empty packages, and packages without supported metadata. ZIP64 and compression support remain limited by the underlying ZIP reader.
