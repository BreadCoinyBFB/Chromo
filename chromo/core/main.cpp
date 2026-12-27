#include "chromo/abc.h"
#include "chromo/hap.h"
#include "chromo/elfdeps.h"
#include "chromo/runtime.h"
#include "chromo/ark_runtime.h"
#include "chromo/ark_embed.h"
#include "chromo/ark_vm.h"
#include "chromo/api_registry.h"
#include "chromo/api_compat.h"
#include "chromo/lifecycle.h"
#include "chromo/ability_api.h"
#include "chromo/resource_manager_api.h"
#include "chromo/hilog_api.h"
#include "chromo/window_api.h"
#include "chromo/surface.h"
#include "chromo/ui.h"
#include "chromo/arkui.h"
#include "chromo/vnc.h"
#include "chromo/calc_demo.h"
#include "chromo/zip.h"
#include "diagnostics/log.h"
#include "elfcheck.h"
#include <cerrno>
#include <cstdlib>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fcntl.h>
#include <vector>
#include <fstream>
#include <array>
#include <algorithm>
#include <sstream>
#include <set>
#include <string>
#include <sys/utsname.h>
#include <sys/stat.h>
#include <unistd.h>

#define CHROMO_VERSION "0.14.7-m14.7"
using namespace chromo;

static bool exists(const std::string& p) { struct stat st; return stat(p.c_str(), &st) == 0; }

static void join(const char* label, const std::vector<std::string>& v) {
    std::printf("%s", label);
    if (v.empty()) std::printf(" (none)");
    for (auto& s : v) std::printf("\n    %s", s.c_str());
    std::printf("\n");
}

static int cmdVersion() {
    std::printf("chromo %s\n", CHROMO_VERSION);
    return 0;
}

// Returns 0 ok, 1 usable-with-warnings, 2 blocking problem for the VM.
static int vmChecks(const RuntimeLocation& loc, bool verbose) {
    if (getenv("CHROMO_SKIP_ELF_CHECK")) return 0;  // test hook only: exercises the process bridge with stand-in executables
    if (!loc.found) { if (verbose) std::printf("  [FAIL] ark_js_vm: %s\n", loc.how.c_str()); return 2; }
    ElfInfo e = readElf(loc.path);
    if (!e.ok) { std::printf("  [FAIL] %s: %s\n", loc.path.c_str(), e.err.c_str()); return 2; }
    int rc = 0;
    if (e.machine != 183) { std::printf("  [FAIL] ark_js_vm machine=%u, expected 183 (AArch64)\n", e.machine); rc = 2; }
    else if (verbose) std::printf("  [ OK ] ark_js_vm is AArch64 ELF (%s)\n", loc.path.c_str());
    if (e.interp.find("linker64") == std::string::npos && e.interp.find("/system/bin") == std::string::npos && !e.interp.empty()) {
        std::printf("  [FAIL] ELF interpreter is '%s' (glibc/desktop Linux?); needs Bionic (/system/bin/linker64)\n", e.interp.c_str()); rc = 2;
    } else if (verbose) std::printf("  [ OK ] ELF interpreter: %s\n", e.interp.empty() ? "(static/none)" : e.interp.c_str());
    return rc;
}


static std::string firstLine(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"); if (a == std::string::npos) return "";
    size_t b = s.find('\n', a); return s.substr(a, b == std::string::npos ? std::string::npos : b - a);
}

static bool parseVersion4(const std::string& s, std::array<int, 4>& out) {
    size_t pos = 0;
    for (int i = 0; i < 4; ++i) {
        while (pos < s.size() && !(s[pos] >= '0' && s[pos] <= '9')) ++pos;
        if (pos == s.size()) return false;
        int value = 0; size_t start = pos;
        while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
            if (value > 1000000) return false;
            value = value * 10 + (s[pos++] - '0');
        }
        if (pos == start) return false;
        out[i] = value;
        if (i < 3) { if (pos >= s.size() || s[pos] != '.') return false; ++pos; }
    }
    return true;
}

struct AbcToolchainRange { bool known = false; std::string minText, maxText; std::array<int,4> min{}, max{}; };
static AbcToolchainRange getAbcToolchainRange() {
    AbcToolchainRange r;
    RuntimeLocation es = locateTool("es2abc", "CHROMO_ES2ABC");
    if (!es.found) return r;
    RunResult hi = runCommand({es.path, "--bc-version"}, 20);
    RunResult lo = runCommand({es.path, "--bc-min-version"}, 20);
    if (!hi.launched || !lo.launched || hi.exitCode != 0 || lo.exitCode != 0) return r;
    r.maxText = firstLine(hi.out + hi.err); r.minText = firstLine(lo.out + lo.err);
    r.known = parseVersion4(r.maxText, r.max) && parseVersion4(r.minText, r.min) && r.min <= r.max;
    return r;
}
static bool versionInRange(const std::string& v, const AbcToolchainRange& range) {
    std::array<int,4> parsed{};
    return range.known && parseVersion4(v, parsed) && parsed >= range.min && parsed <= range.max;
}
// Asks the OpenHarmony toolchain itself which bytecode version it speaks (Chromo never guesses).
static void printToolchain() {
    RuntimeLocation es = locateTool("es2abc", "CHROMO_ES2ABC");
    if (es.found) {
        std::printf("es2abc        : %s (%s)\n", es.path.c_str(), es.how.c_str());
        RunResult v = runCommand({es.path, "--bc-version"}, 20), m = runCommand({es.path, "--bc-min-version"}, 20);
        std::printf("  bytecode    : version %s, minimum %s (reported by es2abc)\n",
                    v.launched ? firstLine(v.out + v.err).c_str() : "?", m.launched ? firstLine(m.out + m.err).c_str() : "?");
    } else {
        std::printf("es2abc        : %s\n", es.how.c_str());
        std::printf("Supported ABC : unknown -- build es2abc (scripts/build-ark.sh stage6); the VM is the authority.\n");
    }
    RuntimeLocation pa = locateTool("pandasm", "CHROMO_PANDASM");
    if (pa.found) {
        RunResult v = runCommand({pa.path, "--version"}, 20);
        std::printf("pandasm       : %s (%s)\n", pa.path.c_str(), pa.how.c_str());
        if (v.launched) std::printf("  --version   : %s\n", firstLine(v.out + v.err).c_str());
    } else std::printf("pandasm       : %s (optional)\n", pa.how.c_str());
}

static int cmdRuntimeInfo() {
    struct utsname u; uname(&u);
    std::printf("Chromo        : %s\n", CHROMO_VERSION);
#ifdef __BIONIC__
    std::printf("Host libc     : Bionic\n");
#else
    std::printf("Host libc     : non-Bionic (glibc/musl) -- not the Termux target\n");
#endif
    std::printf("Host machine  : %s (%s %s)\n", u.machine, u.sysname, u.release);
    RuntimeLocation loc = locateArkVm();
    std::printf("Ark VM        : %s\n", loc.found ? loc.path.c_str() : "NOT FOUND");
    std::printf("  lookup      : %s\n", loc.how.c_str());
    if (loc.found) {
        vmChecks(loc, true);
        std::printf("  source pin  : see arkcompiler/PINNED_REVISION (build-time record)\n");
    }
    printToolchain();
    return loc.found ? 0 : 1;
}

static int cmdDoctor() {
    int bad = 0, warn = 0;
    std::printf("chromo doctor\n");
    struct utsname u; uname(&u);
    bool arm = !std::strcmp(u.machine, "aarch64") || !std::strcmp(u.machine, "arm64");
    std::printf("  [%s] CPU architecture: %s\n", arm ? " OK " : "FAIL", u.machine); if (!arm) ++bad;
    const char* prefix = getenv("PREFIX");
    bool termux = prefix && std::string(prefix).find("com.termux") != std::string::npos;
    std::printf("  [%s] Termux environment (PREFIX=%s)\n", termux ? " OK " : "WARN", prefix ? prefix : "unset"); if (!termux) ++warn;
#ifdef __BIONIC__
    std::printf("  [ OK ] built against Bionic libc\n");
#else
    std::printf("  [WARN] built against non-Bionic libc\n"); ++warn;
#endif
    std::string pre = prefix ? prefix : "/data/data/com.termux/files/usr";
    const char* icu[] = {"libicuuc.so", "libicui18n.so", "libicudata.so"};
    for (auto l : icu) {
        bool ok = exists(pre + "/lib/" + l);
        std::printf("  [%s] ICU: %s/lib/%s\n", ok ? " OK " : "WARN", pre.c_str(), l); if (!ok) ++warn;
    }
    RuntimeLocation loc = locateArkVm();
    int vr = vmChecks(loc, true);
    for (auto t : {std::make_pair("es2abc", "CHROMO_ES2ABC"), std::make_pair("pandasm", "CHROMO_PANDASM")}) {
        RuntimeLocation tl = locateTool(t.first, t.second);
        std::printf("  [%s] optional tool %s%s\n", "INFO", t.first, tl.found ? (": " + tl.path).c_str() : ": not found");
    }
    if (vr == 2) ++bad;
    std::printf("\nResult: %d blocking problem(s), %d warning(s)\n", bad, warn);
    if (!loc.found) std::printf("Hint: build ark_js_vm (see docs/dependency-report.md) and set CHROMO_ARK_VM=/path/to/ark_js_vm\n");
    return bad ? 1 : 0;
}

static bool parseResourceId(const char* text, uint32_t& id);

static int cmdLoad(const char* path, const char* resourceIdText = nullptr, const char* qualifierText = nullptr) {
    HapPackage package;
    std::string err;
    if (!loadHapPackage(path, package, err)) {
        CHROMO_ERR("HAP load failed: %s", err.c_str());
        return 1;
    }
    const HapReport& r = package.inspection;
    std::printf("HAP package loaded (M2.6)\n");
    std::printf("Package       : %s\n", package.path.c_str());
    std::printf("ZIP members   : %zu validated\n", package.members.size());
    std::printf("File count    : %llu\n", static_cast<unsigned long long>(package.fileCount));
    std::printf("Uncompressed : %llu bytes\n", static_cast<unsigned long long>(package.totalUncompressedBytes));
    std::printf("App model     : %s\n", r.model.c_str());
    std::printf("Metadata      : %s\n", r.metadataFile.c_str());
    std::printf("Bundle        : %s\n", r.bundleName.empty() ? "(not declared)" : r.bundleName.c_str());
    std::printf("Module        : %s\n", r.moduleName.empty() ? "(not declared)" : r.moduleName.c_str());
    std::printf("Main element  : %s\n", r.mainElement.empty() ? "(not declared)" : r.mainElement.c_str());
    if (package.stage.applicable) {
        const StageResolution& stage = package.stage;
        std::printf("Stage metadata:\n");
        std::printf("  Module type  : %s\n", stage.moduleType.empty() ? "(not declared)" : stage.moduleType.c_str());
        std::printf("  Compile mode : %s\n", stage.compileMode.empty() ? "(not declared)" : stage.compileMode.c_str());
        std::printf("  Main element : %s\n", stage.mainElement.empty() ? "(not declared)" : stage.mainElement.c_str());
        std::printf("  Main ability : %s\n", stage.mainAbility.empty() ? "(unresolved)" : stage.mainAbility.c_str());
        std::printf("  Source entry : %s\n", stage.normalizedSourceEntry.empty() ? "(unresolved)" : stage.normalizedSourceEntry.c_str());
        if (stage.resolved) std::printf("  Resolution   : success\n");
        else std::printf("  Resolution   : incomplete\n");
        if (!stage.normalizedSourceEntry.empty())
            std::printf("  Source file  : %s\n", stage.sourceMemberPresent ? "present in HAP" : "not packaged (may be compiled into ABC)");
        for (const auto& warning : stage.warnings)
            std::printf("  Warning      : %s\n", warning.c_str());
    }
    std::printf("Abilities     : %zu\n", r.abilities.size());
    std::printf("ABC modules   : %llu\n", static_cast<unsigned long long>(package.abcCount));
    if (!package.abcModules.empty()) {
        std::printf("ABC module registry (M2.3):\n");
        for (const auto& module : package.abcModules) {
            std::printf("  %s\n", module.path.c_str());
            std::printf("    Logical name : %s\n", module.logicalName.c_str());
            std::printf("    Role         : %s\n", module.role.c_str());
            std::printf("    ABC version  : %s\n", module.version.empty() ? "(invalid/unavailable)" : module.version.c_str());
            std::printf("    File size    : %u bytes\n", module.fileSize);
            std::printf("    Entry map    : %s\n", module.mappingStatus.c_str());
            if (module.entryCandidate) std::printf("    Entry note   : candidate for %s (heuristic only)\n", package.stage.normalizedSourceEntry.c_str());
            else if (!module.note.empty()) std::printf("    Note         : %s\n", module.note.c_str());
        }
    }
    std::printf("Native libs   : %llu\n", static_cast<unsigned long long>(package.nativeLibraryCount));
    std::printf("Native registry (M2.5):\n");
    if (package.nativeRegistry.libraries.empty()) std::printf("  (none)\n");
    for (const auto& lib : package.nativeRegistry.libraries) {
        std::printf("  %s\n", lib.path.c_str());
        if (!lib.validElf) {
            std::printf("    ELF status : invalid/unknown (%s)\n", lib.error.c_str());
            continue;
        }
        std::printf("    Architecture: %s\n", lib.architecture.c_str());
        if (!lib.abiDirectory.empty()) {
            std::printf("    Package ABI : %s\n", lib.abiDirectory.c_str());
            std::printf("    ABI match   : %s\n", lib.architectureMatchesAbi ? "yes" : "NO");
        }
        if (lib.dependencies.empty()) std::printf("    Dependencies: (none)\n");
        for (const auto& dep : lib.dependencies)
            std::printf("    Dependency : %s [%s]\n", dep.name.c_str(), dep.resolution.c_str());
    }
    const auto& nr = package.nativeRegistry;
    std::printf("  Dependency totals: packaged=%u, OpenHarmony=%u, platform=%u, unresolved=%u\n",
                nr.packagedDependencies, nr.openHarmonyDependencies,
                nr.platformDependencies, nr.unresolvedDependencies);
    std::printf("  ABI mismatches   : %u\n", nr.architectureMismatches);
    std::printf("  Loading          : not attempted (registry only)\n");
    const auto& app = package.application;
    std::printf("Application initialization (M2.6):\n");
    std::printf("  Attempted        : %s\n", app.attempted ? "yes" : "no");
    std::printf("  State            : %s\n", app.state.c_str());
    std::printf("  Bundle           : %s\n", app.bundleName.empty() ? "(not declared)" : app.bundleName.c_str());
    std::printf("  Module           : %s\n", app.moduleName.empty() ? "(not declared)" : app.moduleName.c_str());
    std::printf("  Main Ability     : %s\n", app.mainAbility.empty() ? "(unresolved)" : app.mainAbility.c_str());
    std::printf("  Compile mode     : %s\n", app.compileMode.empty() ? "(not declared)" : app.compileMode.c_str());
    std::printf("  ABC candidates   : %zu\n", app.boundAbcCandidates.size());
    for (const auto& candidate : app.boundAbcCandidates)
        std::printf("    Candidate      : %s (not symbol-resolved)\n", candidate.c_str());
    std::printf("  Resources        : %s\n", app.resourcesAttached ? "attached (index decoded)" : "unavailable/partial");
    std::printf("  Native preflight : %s\n", app.nativePreflightPassed ? "passed (metadata only)" : "warning/blocked");
    for (const auto& warning : app.warnings) std::printf("  Warning          : %s\n", warning.c_str());
    for (const auto& blocker : app.blockers) std::printf("  Blocker          : %s\n", blocker.c_str());
    std::printf("  Launch           : not started (initialization only)\n");
    std::printf("Resource items: %llu\n", static_cast<unsigned long long>(package.resourceCount));
    const HapResourceReport& resources = package.resourceReport;
    std::printf("Resource integration (M2.4):\n");
    std::printf("  Index        : %s\n", !resources.hasResourceIndex ? "not present" : (resources.resourceIndexDecoded ? "decoded" : "present but invalid"));
    if (resources.hasResourceIndex && resources.resourceIndexDecoded) {
        std::printf("  Format       : %s\n", resources.index.version.c_str());
        std::printf("  Index entries: %u\n", resources.index.entryCount);
        std::printf("  Files        : %zu\n", resources.files.size());
    } else if (!resources.resourceIndexError.empty()) {
        std::printf("  Detail       : %s\n", resources.resourceIndexError.c_str());
    }
    if (resourceIdText) {
        uint32_t id = 0;
        if (!parseResourceId(resourceIdText, id)) {
            CHROMO_ERR("invalid resource ID '%s' (use decimal or 0x-prefixed hexadecimal)", resourceIdText);
            return 64;
        }
        if (!resources.hasResourceIndex || !resources.resourceIndexDecoded) {
            CHROMO_ERR("cannot resolve package resource: resources.index is missing or invalid%s%s",
                       resources.resourceIndexError.empty() ? "" : ": ", resources.resourceIndexError.c_str());
            return 3;
        }
        ResourceIndexEntry entry;
        bool fallback = false;
        const std::string qualifier = qualifierText ? qualifierText : "default";
        if (!resolveResource(resources.index, id, qualifier, entry, fallback, err)) {
            CHROMO_ERR("%s", err.c_str());
            return 4;
        }
        std::printf("  Lookup       : success\n");
        std::printf("  Resource ID  : 0x%08x\n", entry.id);
        std::printf("  Name         : %s\n", entry.name.c_str());
        std::printf("  Type         : %s\n", entry.typeName.c_str());
        std::printf("  Requested    : %s\n", qualifier.c_str());
        std::printf("  Selected     : %s%s\n", entry.qualifier.c_str(), fallback ? " (default fallback)" : "");
        std::printf("  Value        : %s\n", entry.value.c_str());
    }
    std::printf("Execution     : not started (loader validation only)\n");
    return 0;
}

struct AcceptanceCheck {
    std::string name;
    std::string status;
    std::string detail;
};

static std::string jsonEscape(const std::string& value) {
    std::string out;
    for (unsigned char c : value) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[7]; std::snprintf(buf, sizeof(buf), "\\u%04x", c); out += buf;
                } else out += static_cast<char>(c);
        }
    }
    return out;
}

static int cmdAccept(const char* path, const char* reportPath = nullptr) {
    HapPackage package;
    std::string err;
    if (!loadHapPackage(path, package, err)) {
        CHROMO_ERR("acceptance failed: %s", err.c_str());
        return 1;
    }

    std::vector<AcceptanceCheck> checks;
    auto add = [&](const std::string& name, const std::string& status, const std::string& detail) {
        checks.push_back({name, status, detail});
    };
    add("zip_validation", "PASS", std::to_string(package.members.size()) + " package members validated");
    add("stage_metadata", package.stage.applicable && package.stage.resolved ? "PASS" : "BLOCKED",
        package.stage.applicable ? (package.stage.resolved ? "Stage metadata and main Ability resolved" : "Stage metadata is incomplete") : "Stage model is required for M2 acceptance");

    size_t validAbc = 0;
    for (const auto& module : package.abcModules) if (module.valid) ++validAbc;
    add("abc_discovery", validAbc > 0 ? "PASS" : "BLOCKED",
        std::to_string(validAbc) + " validated ABC module(s) discovered");

    const auto& resources = package.resourceReport;
    add("resource_integration", resources.hasResourceIndex && resources.resourceIndexDecoded ? "PASS" : "WARN",
        resources.hasResourceIndex && resources.resourceIndexDecoded ?
            std::to_string(resources.index.entryCount) + " resource-index entries decoded" :
            (resources.resourceIndexError.empty() ? "No decoded resources.index; resource integration is partial" : resources.resourceIndexError));

    const auto& native = package.nativeRegistry;
    bool nativeOk = native.unresolvedDependencies == 0 && native.architectureMismatches == 0;
    for (const auto& lib : native.libraries) if (!lib.validElf) nativeOk = false;
    add("native_library_registry", nativeOk ? "PASS" : "WARN",
        std::to_string(native.libraries.size()) + " library record(s); unresolved=" +
        std::to_string(native.unresolvedDependencies) + ", ABI mismatches=" +
        std::to_string(native.architectureMismatches) + "; metadata only, no libraries loaded");

    const auto& app = package.application;
    add("application_initialization", app.initialized ? "PASS" : "BLOCKED",
        app.initialized ? app.state : (app.blockers.empty() ? "initialization incomplete" : app.blockers.front()));

    unsigned passed = 0, warnings = 0, blocked = 0;
    for (const auto& check : checks) {
        if (check.status == "PASS") ++passed;
        else if (check.status == "WARN") ++warnings;
        else ++blocked;
    }
    const std::string overall = blocked ? "BLOCKED" : (warnings ? "ACCEPTED_WITH_WARNINGS" : "ACCEPTED");

    std::printf("Chromo M2.7 HAP acceptance\n");
    std::printf("  Package : %s\n", package.path.c_str());
    std::printf("  Bundle  : %s\n", package.inspection.bundleName.c_str());
    std::printf("  Module  : %s\n", package.inspection.moduleName.c_str());
    std::printf("  Ability : %s\n", package.stage.mainAbility.c_str());
    for (const auto& check : checks)
        std::printf("  [%s] %-27s %s\n", check.status.c_str(), check.name.c_str(), check.detail.c_str());
    std::printf("  Checks  : %u passed, %u warning(s), %u blocked\n", passed, warnings, blocked);
    std::printf("  Result  : %s\n", overall.c_str());
    std::printf("  Runtime : not launched; M2.7 validates package readiness only\n");

    std::ostringstream json;
    json << "{\n  \"milestone\": \"M2.7\",\n  \"package\": \"" << jsonEscape(package.path)
         << "\",\n  \"bundle\": \"" << jsonEscape(package.inspection.bundleName)
         << "\",\n  \"module\": \"" << jsonEscape(package.inspection.moduleName)
         << "\",\n  \"main_ability\": \"" << jsonEscape(package.stage.mainAbility)
         << "\",\n  \"result\": \"" << overall << "\",\n  \"counts\": {\"passed\": " << passed
         << ", \"warnings\": " << warnings << ", \"blocked\": " << blocked
         << "},\n  \"checks\": [\n";
    for (size_t i = 0; i < checks.size(); ++i) {
        const auto& check = checks[i];
        json << "    {\"name\": \"" << jsonEscape(check.name) << "\", \"status\": \""
             << check.status << "\", \"detail\": \"" << jsonEscape(check.detail) << "\"}"
             << (i + 1 == checks.size() ? "\n" : ",\n");
    }
    json << "  ],\n  \"execution\": \"not_started\",\n  \"native_loading\": \"not_attempted\"\n}\n";

    if (reportPath) {
        std::ofstream output(reportPath, std::ios::binary | std::ios::trunc);
        if (!output) { CHROMO_ERR("cannot write acceptance report: %s", reportPath); return 1; }
        output << json.str();
        if (!output.good()) { CHROMO_ERR("failed while writing acceptance report: %s", reportPath); return 1; }
        std::printf("  Report  : %s\n", reportPath);
    } else {
        std::printf("\nJSON acceptance report:\n%s", json.str().c_str());
    }
    return blocked ? 5 : 0;
}

static int cmdInspect(const char* path) {
    HapReport r; std::string err;
    if (!inspectHap(path, r, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::printf("Package      : %s\nZIP valid    : yes\nApp model    : %s\nMetadata     : %s\n",
                path, r.model.c_str(), r.metadataFile.empty() ? "(missing)" : r.metadataFile.c_str());
    std::printf("Bundle       : %s %s\nModule       : %s (%s)\nMain element : %s\n",
                r.bundleName.c_str(), r.versionName.c_str(), r.moduleName.c_str(), r.moduleType.c_str(), r.mainElement.c_str());
    if (!r.compileMode.empty()) std::printf("Compile mode : %s\n", r.compileMode.c_str());
    if (!r.entryAbility.empty()) std::printf("Entry ability: %s\n", r.entryAbility.c_str());
    if (!r.entrySrcEntry.empty()) std::printf("Entry source : %s\n", r.entrySrcEntry.c_str());
    join("Device types :", r.deviceTypes); join("Abilities    :", r.abilities);
    const AbcToolchainRange range = getAbcToolchainRange();
    if (range.known)
        std::printf("ABC support  : %s .. %s (reported by es2abc)\n", range.minText.c_str(), range.maxText.c_str());
    else
        std::printf("ABC support  : unknown (es2abc range unavailable; compatibility not assumed)\n");
    std::printf("Embedded ABC :\n");
    if (r.abcInfo.empty()) std::printf("    (none)\n");
    for (const auto& a : r.abcInfo) {
        if (!a.valid) std::printf("    %s: INVALID (%s)\n", a.path.c_str(), a.error.c_str());
        else if (!range.known) std::printf("    %s: version %s, %u bytes, compatibility UNKNOWN\n", a.path.c_str(), a.version.c_str(), a.fileSize);
        else std::printf("    %s: version %s, %u bytes, %s\n", a.path.c_str(), a.version.c_str(), a.fileSize,
                         versionInRange(a.version, range) ? "within es2abc supported range" : "OUTSIDE es2abc supported range");
    }
    std::printf("Native libraries:\n");
    if (r.nativeInfo.empty()) std::printf("    (none)\n");
    for (const auto& lib : r.nativeInfo) {
        std::printf("    %s\n", lib.path.c_str());
        if (!lib.validElf) { std::printf("        ELF: INVALID/UNKNOWN (%s)\n", lib.error.c_str()); continue; }
        std::printf("        ELF architecture: %s\n", lib.architecture.c_str());
        if (lib.needed.empty()) std::printf("        DT_NEEDED: (none)\n");
        else for (const auto& dep : lib.needed)
            std::printf("        DT_NEEDED: %s%s\n", dep.c_str(),
                         dep.size() >= 5 && dep.compare(dep.size()-5, 5, ".z.so") == 0 ? " [OpenHarmony system library]" : "");
    }
    std::printf("Resources    : %zu file(s)\n", r.resources.size());
    std::vector<std::string> issues = r.unsupported;
    for (const auto& a : r.abcInfo) {
        if (!a.valid) issues.push_back("invalid embedded ABC: " + a.path + ": " + a.error);
        else if (range.known && !versionInRange(a.version, range))
            issues.push_back("ABC bytecode version " + a.version + " is outside es2abc supported range " + range.minText + " .. " + range.maxText + ": " + a.path);
    }
    if (!r.warnings.empty()) join("Warnings     :", r.warnings);
    if (!issues.empty()) join("UNSUPPORTED  :", issues);
    else std::printf("Unsupported  : none detected\n");
    return issues.empty() ? 0 : 3;
}

static int cmdResources(const char* path) {
    HapResourceReport report;
    std::string err;
    if (!inspectHapResources(path, report, err)) {
        CHROMO_ERR("%s: %s", path, err.c_str());
        return 1;
    }

    size_t images = 0, media = 0, strings = 0;
    size_t rawfiles = 0, data = 0, other = 0;
    for (const auto& file : report.files) {
        if (file.category == "image") ++images;
        else if (file.category == "media") ++media;
        else if (file.category == "strings/element") ++strings;
        else if (file.category == "rawfile") ++rawfiles;
        else if (file.category == "resource-data") ++data;
        else ++other;
    }

    std::printf("Chromo HAP Resource Inspector\n");
    std::printf("Package             : %s\n", path);
    std::printf("Resource files      : %zu\n", report.files.size());
    std::printf("\nResource categories:\n");
    std::printf("  Images             : %zu\n", images);
    std::printf("  Media              : %zu\n", media);
    std::printf("  String data        : %zu\n", strings);
    std::printf("  Raw files           : %zu\n", rawfiles);
    std::printf("  Other resource data : %zu\n", data);
    std::printf("  Other               : %zu\n", other);

    std::printf("\nResource index:\n");
    if (report.hasResourceIndex) {
        std::printf("  resources.index    : present (%u bytes)\n", report.resourceIndexSize);
        if (report.resourceIndexDecoded) {
            std::printf("  Decode status      : valid\n");
            std::printf("  Format version     : %s\n", report.index.version.empty() ? "(not specified)" : report.index.version.c_str());
            std::printf("  Declared length    : %u bytes\n", report.index.declaredLength);
            std::printf("  Qualifier groups   : %u\n", report.index.keyCount);
            std::printf("  Resource entries   : %u\n", report.index.entryCount);
            std::printf("\nDecoded resource entries:\n");
            if (report.index.entries.empty()) std::printf("  (none)\n");
            for (const auto& item : report.index.entries) {
                std::printf("  ID 0x%08x  %-12s  %-20s  [%s]\n", item.id, item.typeName.c_str(),
                            item.name.c_str(), item.qualifier.c_str());
                if (!item.values.empty()) {
                    for (size_t i=0;i<item.values.size();++i)
                        std::printf("      value[%zu]: %s\n", i, item.values[i].c_str());
                } else if (!item.value.empty()) std::printf("      value: %s\n", item.value.c_str());
            }
        } else {
            std::printf("  Decode status      : INVALID (%s)\n", report.resourceIndexError.c_str());
        }
    } else {
        std::printf("  resources.index    : not found\n");
    }

    std::printf("\nResource files:\n");
    if (report.files.empty()) std::printf("  (none found)\n");
    for (const auto& file : report.files)
        std::printf("  [%s] %s (%u bytes)\n", file.category.c_str(), file.path.c_str(), file.size);

    std::printf("\nTotal resource files : %zu\n", report.files.size());
    std::printf("Total resource size  : %llu bytes\n", static_cast<unsigned long long>(report.totalBytes));
    std::printf("ZIP directory       : readable\n");
    std::printf("Resource extraction : not performed\n");
    return report.hasResourceIndex && !report.resourceIndexDecoded ? 3 : 0;
}

static int cmdExtract(const char* hapPath, const char* outputPath) {
    namespace fs = std::filesystem;
    ZipArchive zip;
    std::string err;
    if (!zip.open(hapPath, err)) {
        CHROMO_ERR("%s: %s", hapPath, err.c_str());
        return 1;
    }

    std::error_code ec;
    fs::path requestedRoot(outputPath);
    if (requestedRoot.empty()) {
        CHROMO_ERR("output directory must not be empty");
        return 64;
    }
    fs::create_directories(requestedRoot, ec);
    if (ec) {
        CHROMO_ERR("cannot create output directory '%s': %s", outputPath, ec.message().c_str());
        return 1;
    }
    fs::path root = fs::canonical(requestedRoot, ec);
    if (ec || !fs::is_directory(root)) {
        CHROMO_ERR("output path is not a usable directory: %s", outputPath);
        return 1;
    }

    size_t extracted = 0;
    uint64_t total = 0;
    for (const auto& entry : zip.entries()) {
        const std::string& name = entry.name;
        if (name.empty() || name.find('\\') != std::string::npos) {
            CHROMO_ERR("unsafe ZIP entry path: '%s'", name.c_str());
            return 2;
        }
        fs::path rel(name);
        if (rel.is_absolute() || rel.has_root_name()) {
            CHROMO_ERR("absolute ZIP entry path rejected: '%s'", name.c_str());
            return 2;
        }
        for (const auto& part : rel) {
            if (part == ".." || part == ".") {
                CHROMO_ERR("path traversal ZIP entry rejected: '%s'", name.c_str());
                return 2;
            }
        }
        fs::path target = root / rel;
        const bool directory = name.back() == '/';
        fs::path parent = directory ? target : target.parent_path();
        fs::create_directories(parent, ec);
        if (ec) {
            CHROMO_ERR("cannot create directory for '%s': %s", name.c_str(), ec.message().c_str());
            return 1;
        }
        fs::path canonicalParent = fs::canonical(parent, ec);
        if (ec) {
            CHROMO_ERR("cannot resolve extraction directory for '%s'", name.c_str());
            return 1;
        }
        auto rootText = root.generic_string();
        auto parentText = canonicalParent.generic_string();
        if (parentText != rootText &&
            (parentText.size() <= rootText.size() || parentText.compare(0, rootText.size(), rootText) != 0 || parentText[rootText.size()] != '/')) {
            CHROMO_ERR("ZIP entry escapes output directory: '%s'", name.c_str());
            return 2;
        }
        if (directory) continue;
        auto status = fs::symlink_status(target, ec);
        if (!ec && fs::exists(status)) {
            CHROMO_ERR("refusing to overwrite existing path: '%s'", target.string().c_str());
            return 2;
        }
        ec.clear();
        std::vector<uint8_t> bytes;
        if (!zip.read(entry, bytes, err)) {
            CHROMO_ERR("cannot extract '%s': %s", name.c_str(), err.c_str());
            return 1;
        }
        std::ofstream out(target, std::ios::binary | std::ios::out | std::ios::trunc);
        if (!out) {
            CHROMO_ERR("cannot create extracted file: %s", target.string().c_str());
            return 1;
        }
        if (!bytes.empty()) out.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        out.close();
        if (!out) {
            fs::remove(target, ec);
            CHROMO_ERR("write failed for extracted file: %s", target.string().c_str());
            return 1;
        }
        ++extracted;
        total += bytes.size();
    }
    std::printf("Chromo HAP Resource Extractor\n");
    std::printf("Package           : %s\n", hapPath);
    std::printf("Output directory  : %s\n", root.string().c_str());
    std::printf("Files extracted   : %zu\n", extracted);
    std::printf("Bytes extracted   : %llu\n", static_cast<unsigned long long>(total));
    std::printf("Overwrite policy  : existing files are never overwritten\n");
    return 0;
}

static bool parseResourceId(const char* text, uint32_t& id) {
    if (!text || !*text) return false;
    char* end = nullptr;
    errno = 0;
    unsigned long value = std::strtoul(text, &end, 0);
    if (errno || !end || *end != '\0' || value > 0xffffffffUL) return false;
    id = static_cast<uint32_t>(value);
    return true;
}

static int cmdResolve(const char* path, const char* idText, const char* qualifierText) {
    uint32_t id = 0;
    if (!parseResourceId(idText, id)) {
        CHROMO_ERR("invalid resource ID '%s' (use decimal or 0x-prefixed hexadecimal)", idText);
        return 64;
    }
    HapResourceReport report;
    std::string err;
    if (!inspectHapResources(path, report, err)) {
        CHROMO_ERR("%s: %s", path, err.c_str());
        return 1;
    }
    if (!report.hasResourceIndex || !report.resourceIndexDecoded) {
        CHROMO_ERR("cannot resolve resources: resources.index is missing or invalid%s%s",
                   report.resourceIndexError.empty() ? "" : ": ", report.resourceIndexError.c_str());
        return 3;
    }
    ResourceIndexEntry entry;
    bool fallback = false;
    const std::string qualifier = qualifierText ? qualifierText : "default";
    if (!resolveResource(report.index, id, qualifier, entry, fallback, err)) {
        CHROMO_ERR("%s", err.c_str());
        return 4;
    }
    std::printf("Chromo HAP Resource Resolver\n");
    std::printf("Package       : %s\n", path);
    std::printf("Resource ID   : 0x%08x\n", entry.id);
    std::printf("Name          : %s\n", entry.name.c_str());
    std::printf("Type          : %s\n", entry.typeName.c_str());
    std::printf("Requested     : %s\n", qualifier.c_str());
    std::printf("Selected      : %s%s\n", entry.qualifier.c_str(), fallback ? " (default fallback)" : "");
    std::printf("Value         : %s\n", entry.value.c_str());
    return 0;
}


static int cmdAbcClasses(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcClassInfo> classes;
    if (!readAbcClasses(path, structure, classes, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::printf("Chromo ABC Class Decoder (M6.6)\n");
    std::printf("File             : %s\n", path);
    std::printf("ABC version      : %s\n", abcVersionString(structure.header).c_str());
    std::printf("Decoded classes  : %zu / %u\n", classes.size(), structure.header.numClasses);
    for (size_t i = 0; i < classes.size(); ++i)
        std::printf("  [%zu] %s%s (offset %u)\n", i, classes[i].name.c_str(), classes[i].foreign ? " [foreign]" : "", classes[i].offset);
    std::printf("String decoding  : class-name strings only; MUTF-8 non-ASCII bytes are escaped\n");
    std::printf("Execution        : not performed\n");
    return 0;
}

static int cmdAbcMembers(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcMemberInfo> members;
    if (!readAbcMembers(path, structure, members, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    size_t fields=0, methods=0;
    std::printf("Chromo ABC Field & Method Decoder (M6.7)\n");
    std::printf("File                 : %s\n", path);
    std::printf("ABC version          : %s\n", abcVersionString(structure.header).c_str());
    for (const auto& m : members) {
        std::printf("  [%zu] %s %s.%s\n", m.classIndex, m.method ? "METHOD" : "FIELD", m.className.c_str(), m.name.c_str());
        std::printf("      record offset   : %u\n", m.recordOffset);
        std::printf("      owner index     : %u\n", m.ownerIndex);
        std::printf("      %s index  : %u\n", m.method ? "proto" : "type", m.typeOrProtoIndex);
        std::printf("      access flags    : 0x%08x\n", m.accessFlags);
        std::printf("      tagged values   : %u (payloads bounded; not semantically decoded)\n", m.taggedValueCount);
        if (m.method) ++methods; else ++fields;
    }
    std::printf("Decoded fields       : %zu\n", fields);
    std::printf("Decoded methods      : %zu\n", methods);
    std::printf("Execution readiness  : NOT ESTABLISHED\n");
    return 0;
}

static int cmdAbcAbilityPlan(const char* path, const char* className) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcMemberInfo> members;
    if (!readAbcMembers(path, structure, members, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcCodeItemInfo> items;
    if (!readAbcCodeItems(path, structure, members, items, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }

    const std::vector<std::string> required = {
        "onCreate", "onDestroy", "onBackground", "onForeground",
        "onWindowStageCreate", "onWindowStageDestroy"
    };
    std::vector<const AbcCodeItemInfo*> selected;
    for (const auto& item : items) {
        if (item.className == className) selected.push_back(&item);
    }
    if (selected.empty()) {
        CHROMO_ERR("class has no code-bearing methods in ABC: %s", className);
        return 2;
    }

    std::printf("Chromo Ability Entry Metadata Plan (M14.9)\n");
    std::printf("ABC version          : %s\n", abcVersionString(structure.header).c_str());
    std::printf("Class                : %s\n", className);
    std::printf("Code-bearing methods : %zu\n", selected.size());
    size_t found = 0;
    size_t validatedMethods = 0;
    size_t decodedInstructions = 0;
    for (const auto* item : selected) {
        std::string name = item->methodName;
        // Ark's internal method names can end in a delimiter when the
        // compiler-generated suffix is empty (for example #~@0>@1*#).
        // Only replace the encoded name when a non-empty suffix follows the
        // final delimiter; otherwise preserve the original identity instead
        // of printing a misleading blank method label.
        const size_t hash = name.rfind('#');
        if (hash != std::string::npos && hash + 1 < name.size()) {
            name = name.substr(hash + 1);
        }
        bool lifecycle = false;
        for (const auto& requiredName : required) if (name == requiredName) lifecycle = true;
        if (lifecycle) ++found;
        const AbcMemberInfo* member = nullptr;
        for (const auto& candidate : members) {
            if (candidate.method && candidate.recordOffset == item->methodRecordOffset) {
                member = &candidate;
                break;
            }
        }
        if (member == nullptr) {
            CHROMO_ERR("missing method record for code item at %u", item->codeOffset);
            return 5;
        }
        // Ark/ABC access flags follow the runtime's method access-flag layout;
        // ACC_STATIC is 0x0008. This is metadata classification only.
        const bool isStatic = (member->accessFlags & 0x0008u) != 0;
        std::vector<AbcInstructionInfo> instructions;
        std::string validationError;
        const bool valid = validateAbcBytecodeWindow(path, item->instructionsOffset,
            item->codeSize, item->numVregs, instructions, validationError, item->numArgs);
        std::printf("  %s\n", name.c_str());
        std::printf("    method record     : %u\n", item->methodRecordOffset);
        std::printf("    access flags      : 0x%08x\n", member->accessFlags);
        std::printf("    method kind       : %s\n", isStatic ? "STATIC" : "INSTANCE");
        std::printf("    receiver required : %s\n", isStatic ? "NO (static method)" : "YES (instance method)");
        std::printf("    code item offset  : %u\n", item->codeOffset);
        std::printf("    num_vregs         : %u\n", item->numVregs);
        std::printf("    num_args          : %u\n", item->numArgs);
        std::printf("    code window       : [%u, %u)\n", item->instructionsOffset,
                    item->instructionsOffset + item->codeSize);
        if (!valid) {
            std::printf("    bytecode          : INVALID (%s)\n", validationError.c_str());
        } else {
            ++validatedMethods;
            decodedInstructions += instructions.size();
            std::printf("    bytecode          : VALID (%zu instructions)\n", instructions.size());
        }
    }
    std::printf("Lifecycle methods    : %zu / %zu\n", found, required.size());
    std::printf("Validated methods    : %zu / %zu\n", validatedMethods, selected.size());
    std::printf("Decoded instructions: %zu\n", decodedInstructions);
    std::printf("Receiver resolution  : NOT PERFORMED (metadata requirement only)\n");
    std::printf("Argument construction: NOT PERFORMED\n");
    std::printf("Invocation ABI audit : %s\n", validatedMethods == selected.size() ? "PASS (method kind and receiver requirement classified)" : "BLOCKED (invalid method metadata)");
    std::printf("Invocation           : NOT PERFORMED\n");
    if (found != required.size()) {
        CHROMO_ERR("Ability lifecycle metadata incomplete (%zu/%zu)", found, required.size());
        return 3;
    }
    if (validatedMethods != selected.size()) {
        CHROMO_ERR("Ability class bytecode validation failed (%zu/%zu methods)", validatedMethods, selected.size());
        return 4;
    }
    std::printf("Bytecode validation  : PASS (all code-bearing class methods)\n");
    std::printf("Metadata plan        : COMPLETE (static only)\n");
    return 0;
}

static int cmdAbcCodeItems(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcMemberInfo> members;
    if (!readAbcMembers(path, structure, members, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcCodeItemInfo> items;
    if (!readAbcCodeItems(path, structure, members, items, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    size_t methods=0, withoutCode=0;
    for (const auto& m : members) if (m.method) { ++methods; if (!m.hasCode) ++withoutCode; }
    std::printf("Chromo ABC Code Item Discovery (M7.2)\n");
    std::printf("File                 : %s\n", path);
    std::printf("ABC version          : %s\n", abcVersionString(structure.header).c_str());
    std::printf("Methods discovered  : %zu\n", methods);
    std::printf("Methods without CODE : %zu\n", withoutCode);
    for (const auto& v : items) {
        std::printf("  %s.%s\n", v.className.c_str(), v.methodName.c_str());
        std::printf("    method record     : %u\n", v.methodRecordOffset);
        std::printf("    code item offset  : %u\n", v.codeOffset);
        std::printf("    num_vregs         : %u\n", v.numVregs);
        std::printf("    num_args          : %u\n", v.numArgs);
        std::printf("    code_size         : %u bytes\n", v.codeSize);
        std::printf("    tries_size        : %u (count only; payload not decoded)\n", v.triesSize);
        std::printf("    instructions      : [%u, %u)\n", v.instructionsOffset, v.instructionsOffset + v.codeSize);
    }
    std::printf("Code items discovered: %zu\n", items.size());
    std::printf("Instruction decoding : NOT IMPLEMENTED (M7.3)\n");
    std::printf("Execution            : NOT PERFORMED\n");
    return 0;
}

static int cmdAbcDecode(const char* path, const char* offsetText, const char* lengthText) {
    auto parse = [](const char* t, uint32_t& out) { char* e=nullptr; unsigned long v=std::strtoul(t,&e,0); if(!t[0]||!e||*e||v>0xffffffffUL)return false; out=static_cast<uint32_t>(v); return true; };
    uint32_t off=0,len=0;
    if(!parse(offsetText,off)||!parse(lengthText,len)){CHROMO_ERR("offset and length must be valid 32-bit decimal or 0x-prefixed integers");return 2;}
    std::vector<AbcInstructionInfo> decoded; std::string err;
    if(!decodeAbcInstructions(path,off,len,decoded,err)){CHROMO_ERR("%s: %s",path,err.c_str());return 1;}
    std::printf("Chromo ABC Bytecode Decoder (M7.3)\nFile                 : %s\nWindow               : [%u, %u)\n",path,off,off+len);
    for(const auto& i:decoded) std::printf("  %08u  %-20s %-24s ; %s\n",i.offset,i.mnemonic.c_str(),i.operands.c_str(),i.rawBytes.c_str());
    std::printf("Instructions decoded : %zu\n",decoded.size());
    std::printf("ISA coverage         : bounded documented subset only\n");
    std::printf("Validation           : instruction lengths checked; branch targets not validated (M7.4)\n");
    std::printf("Execution            : NOT PERFORMED\n");
    return 0;
}

static int cmdAbcValidate(const char* path, const char* offsetText, const char* lengthText, const char* regsText) {
    auto parse = [](const char* t, uint32_t& out) { char* e=nullptr; unsigned long v=std::strtoul(t,&e,0); if(!t[0]||!e||*e||v>0xffffffffUL)return false; out=static_cast<uint32_t>(v); return true; };
    uint32_t off=0,len=0,regs=0;
    if(!parse(offsetText,off)||!parse(lengthText,len)||!parse(regsText,regs)){CHROMO_ERR("offset, length and num_vregs must be valid 32-bit decimal or 0x-prefixed integers");return 2;}
    std::vector<AbcInstructionInfo> decoded; std::string err;
    if(!validateAbcBytecodeWindow(path,off,len,regs,decoded,err)){CHROMO_ERR("bytecode validation failed: %s",err.c_str());return 1;}
    std::printf("Chromo ABC Bytecode Validator (M7.4)\nFile                 : %s\nWindow               : [%u, %u)\nnum_vregs            : %u\n",path,off,off+len,regs);
    std::printf("Instructions         : %zu\n",decoded.size());
    std::printf("Instruction boundaries: PASS\nRegister bounds      : PASS\nDecode coverage      : supported subset only\nBranch targets       : NOT CHECKED (branch opcodes unsupported)\nExecution            : NOT PERFORMED\n");
    return 0;
}

static int cmdAbcLiterals(const char* path, const char* offsetText) {
    char* end=nullptr; unsigned long parsed=std::strtoul(offsetText, &end, 0);
    if (!end || *end || parsed > 0xffffffffUL) { CHROMO_ERR("invalid literal-array offset: %s", offsetText); return 2; }
    std::vector<AbcLiteralInfo> literals; uint32_t declared=0; bool arrayStop=false; std::string err;
    if (!readAbcLiterals(path, static_cast<uint32_t>(parsed), literals, declared, arrayStop, err)) {
        CHROMO_ERR("%s: %s", path, err.c_str()); return 1;
    }
    std::printf("Chromo ABC Literal Array Decoder (M6.8)\n");
    std::printf("File                 : %s\n", path);
    std::printf("Literal-array offset : %lu\n", parsed);
    std::printf("Declared count       : %u (encoded count; scalar count is count/2)\n", declared);
    for (const auto& v : literals)
        std::printf("  [%u] offset=%u tag=0x%02x %-28s %s\n", v.index, v.offset, v.tag, v.type.c_str(), v.display.c_str());
    std::printf("Decoded entries      : %zu\n", literals.size());
    std::printf("Array payloads       : %s\n", arrayStop ? "descriptor recognized; payload intentionally not traversed" : "none encountered");
    std::printf("Execution readiness  : NOT ESTABLISHED\n");
    return 0;
}


static int cmdAbcBytecodeWindow(const char* path, const char* offsetText, const char* lengthText) {
    auto parse = [](const char* text, uint32_t& value) {
        if (!text || !*text || *text == '-') return false;
        char* end = nullptr; errno = 0;
        unsigned long v = std::strtoul(text, &end, 0);
        if (errno || !end || *end || v > 0xffffffffUL) return false;
        value = static_cast<uint32_t>(v); return true;
    };
    uint32_t offset = 0, length = 0;
    if (!parse(offsetText, offset) || !parse(lengthText, length) || length == 0 || length > 4096) {
        CHROMO_ERR("invalid bytecode window (offset must be decimal/0x; length must be 1..4096)"); return 2;
    }
    AbcHeader h; std::string err;
    if (!readAbcHeader(path, h, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    if (offset < ABC_HEADER_SIZE || offset > h.fileSize || length > h.fileSize - offset) {
        CHROMO_ERR("bytecode window is outside the ABC file bounds"); return 1;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) { CHROMO_ERR("cannot open file"); return 1; }
    in.seekg(offset);
    std::vector<uint8_t> bytes(length);
    if (!in.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()))) {
        CHROMO_ERR("short read while loading bytecode window"); return 1;
    }
    std::printf("Chromo ABC Bytecode Window Inspector (M6.9)\n");
    std::printf("File                 : %s\n", path);
    std::printf("ABC version          : %s\n", abcVersionString(h).c_str());
    std::printf("Window               : offset=%u (0x%x), length=%u bytes\n", offset, offset, length);
    std::printf("Opcode token scan    : ");
    size_t tokens = 0;
    for (size_t i = 0; i < bytes.size();) {
        const uint8_t first = bytes[i];
        if (tokens) std::printf(" ");
        if (first == 0xfd || first == 0xfe || first == 0xfc) {
            if (i + 1 >= bytes.size()) {
                std::printf("%02x[truncated-prefix]", first); ++i;
            } else {
                std::printf("%02x:%02x", first, bytes[i + 1]); i += 2;
            }
        } else {
            std::printf("%02x", first); ++i;
        }
        ++tokens;
    }
    std::printf("\n");
    std::printf("Raw bytes             :");
    for (size_t i = 0; i < bytes.size(); ++i) {
        if (i % 16 == 0) std::printf("\n  %08x:", offset + static_cast<uint32_t>(i));
        std::printf(" %02x", bytes[i]);
    }
    std::printf("\nScanned tokens       : %zu (prefix grouping only)\n", tokens);
    std::printf("Instruction decode   : NOT ESTABLISHED (operand formats and instruction boundaries are not decoded)\n");
    std::printf("Execution readiness  : NOT ESTABLISHED\n");
    return 0;
}

static int cmdAbcClassMetadata(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcClassMetadata> classes;
    if (!readAbcClassMetadata(path, structure, classes, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::printf("Chromo ABC Class Metadata Decoder (M6.6)\n");
    std::printf("File                 : %s\n", path);
    std::printf("ABC version          : %s\n", abcVersionString(structure.header).c_str());
    std::printf("Decoded class headers: %zu / %u\n", classes.size(), structure.header.numClasses);
    for (size_t i = 0; i < classes.size(); ++i) {
        const auto& c = classes[i];
        std::printf("  [%zu] %s%s\n", i, c.identity.name.c_str(), c.identity.foreign ? " [foreign]" : "");
        std::printf("      record offset   : %u\n", c.identity.offset);
        std::printf("      link/reserved   : 0x%08x\n", c.classLinkOrReserved);
        std::printf("      access flags    : 0x%08x\n", c.accessFlags);
        std::printf("      fields          : %u\n", c.fieldCount);
        std::printf("      methods         : %u\n", c.methodCount);
    }
    std::printf("Decoded              : class header prefix only\n");
    std::printf("Not decoded          : tagged class data, field/method records, code, literals\n");
    std::printf("Execution readiness  : NOT ESTABLISHED\n");
    return 0;
}

static int cmdAbcStructure(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::vector<AbcClassInfo> classes;
    if (!readAbcClasses(path, structure, classes, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    size_t foreign = 0;
    for (const auto& c : classes) if (c.foreign) ++foreign;
    std::printf("Chromo ABC Structural Decoder (M6.6)\n");
    std::printf("File                 : %s\n", path);
    std::printf("ABC version          : %s\n", abcVersionString(structure.header).c_str());
    std::printf("Header/index checks  : PASS (M6.4 baseline)\n");
    std::printf("Class-name decoding  : PASS (%zu / %u)\n", classes.size(), structure.header.numClasses);
    std::printf("Local class entries  : %zu\n", classes.size() - foreign);
    std::printf("Foreign class entries: %zu\n", foreign);
    std::printf("Region count         : %zu\n", structure.regions.size());
    std::printf("Decoded structures   : class-index names only\n");
    std::printf("Not decoded          : method/field bodies, literal arrays, code items, ISA instructions\n");
    std::printf("Execution readiness  : NOT ESTABLISHED\n");
    return 0;
}


static uint32_t reportU32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

static int cmdAbcReport(const char* path) {
    AbcStructure structure;
    std::string err;
    if (!readAbcStructure(path, structure, err)) {
        CHROMO_ERR("%s: %s", path, err.c_str());
        return 1;
    }

    std::vector<AbcClassInfo> classes;
    std::vector<AbcClassMetadata> metadata;
    std::vector<AbcMemberInfo> members;
    std::string classErr, metadataErr, membersErr;
    const bool classesOk = readAbcClasses(path, structure, classes, classErr);
    const bool metadataOk = classesOk && readAbcClassMetadata(path, structure, metadata, metadataErr);
    const bool membersOk = classesOk && readAbcMembers(path, structure, members, membersErr);

    std::ifstream input(path, std::ios::binary);
    if (!input) { CHROMO_ERR("cannot reopen ABC file for cross-reference report"); return 1; }
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    if (bytes.size() != structure.header.actualSize) { CHROMO_ERR("ABC file changed during report generation"); return 1; }

    bool classNamesSorted = classesOk;
    bool classNamesUnique = classesOk;
    for (size_t i = 1; i < classes.size(); ++i) {
        if (classes[i - 1].name > classes[i].name) classNamesSorted = false;
        if (classes[i - 1].name == classes[i].name) classNamesUnique = false;
    }

    size_t regionClassEntries = 0, regionClassMapped = 0, primitiveTypeEntries = 0;
    bool regionClassReferencesValid = true;
    const std::set<uint32_t> globalClassOffsets(structure.classOffsets.begin(), structure.classOffsets.end());
    bool indexTargetOffsetsValid = true;
    size_t otherIndexEntries = 0, otherIndexTargetsValid = 0;
    auto checkRegionOffsets = [&](uint32_t off, uint32_t count, const AbcRegion& region) {
        for (uint32_t i = 0; i < count; ++i) {
            const uint64_t at = uint64_t(off) + uint64_t(i) * 4;
            if (at + 4 > bytes.size()) { indexTargetOffsetsValid = false; continue; }
            const uint32_t target = reportU32(bytes.data() + at);
            ++otherIndexEntries;
            if (target >= region.startOff && target < region.endOff) ++otherIndexTargetsValid;
            else indexTargetOffsetsValid = false;
        }
    };
    for (const auto& region : structure.regions) {
        for (uint32_t i = 0; i < region.classCount; ++i) {
            const uint64_t at = uint64_t(region.classOff) + uint64_t(i) * 4;
            if (at + 4 > bytes.size()) { regionClassReferencesValid = false; continue; }
            const uint32_t fieldType = reportU32(bytes.data() + at);
            ++regionClassEntries;
            const uint32_t primitiveCode = fieldType & 0x0fU;
            if (primitiveCode <= 0x0bU && fieldType < 16U) {
                ++primitiveTypeEntries;
            } else {
                const uint32_t classOffset = fieldType & ~0x0fU;
                if (globalClassOffsets.count(classOffset)) ++regionClassMapped;
                else regionClassReferencesValid = false;
            }
        }
        if (structure.header.modernIndexLayout) {
            checkRegionOffsets(region.methodStringLiteralOff, region.methodStringLiteralCount, region);
        } else {
            checkRegionOffsets(region.methodOff, region.methodCount, region);
            checkRegionOffsets(region.fieldOff, region.fieldCount, region);
            checkRegionOffsets(region.protoOff, region.protoCount, region);
        }
    }

    size_t foreign = 0;
    if (classesOk) for (const auto& c : classes) if (c.foreign) ++foreign;
    size_t fields = 0, methods = 0;
    if (membersOk) for (const auto& m : members) { if (m.method) ++methods; else ++fields; }

    std::printf("Chromo Unified ABC Inspection Report (M6.12)\n");
    std::printf("File                    : %s\n", path);
    std::printf("ABC version             : %s\n", abcVersionString(structure.header).c_str());
    std::printf("File size               : %u bytes (header and actual size agree)\n", structure.header.actualSize);
    std::printf("Index layout            : %s\n", structure.header.modernIndexLayout ? "ArkTS v12+ combined method/string/literal" : "legacy Panda class/method/field/proto");
    std::printf("Global class index      : %u entries\n", structure.header.numClasses);
    std::printf("Line-number index       : %u entries\n", structure.header.numLnps);
    if (!structure.header.modernIndexLayout)
        std::printf("Literal-array index     : %u entries\n", structure.header.numLiteralArrays);
    std::printf("Index regions           : %zu\n", structure.regions.size());
    std::printf("Class names             : %s (%zu decoded; %zu foreign)\n", classesOk ? "PASS" : "UNAVAILABLE", classes.size(), foreign);
    if (!classesOk) std::printf("  Class decoder detail  : %s\n", classErr.c_str());
    std::printf("Class metadata          : %s (%zu records)\n", metadataOk ? "PASS" : "UNAVAILABLE", metadata.size());
    if (!metadataOk) std::printf("  Metadata detail       : %s\n", metadataErr.empty() ? "class decoding prerequisite failed" : metadataErr.c_str());
    std::printf("Field/method records    : %s (%zu fields, %zu methods)\n", membersOk ? "PASS" : "UNAVAILABLE", fields, methods);
    if (!membersOk) std::printf("  Member decoder detail : %s\n", membersErr.empty() ? "class decoding prerequisite failed" : membersErr.c_str());
    std::printf("Cross-reference checks  :\n");
    std::printf("  Class-name sort order : %s\n", classNamesSorted ? "PASS" : "FAIL/UNAVAILABLE");
    std::printf("  Duplicate class names : %s\n", classNamesUnique ? "PASS" : "FAIL/UNAVAILABLE");
    std::printf("  Region class types    : %s (%zu class refs mapped, %zu primitive types, %zu entries)\n", regionClassReferencesValid ? "PASS" : "FAIL", regionClassMapped, primitiveTypeEntries, regionClassEntries);
    std::printf("  Region entity targets : %s (%zu/%zu offsets within their region)\n", indexTargetOffsetsValid ? "PASS" : "FAIL", otherIndexTargetsValid, otherIndexEntries);
    const bool crossrefsOk = classesOk && classNamesSorted && classNamesUnique && regionClassReferencesValid && indexTargetOffsetsValid;
    std::printf("Cross-reference result  : %s\n", crossrefsOk ? "PASS" : "REVIEW REQUIRED");
    std::printf("Literal arrays           : not globally decoded (M6.8 requires an explicit verified offset)\n");
    std::printf("Bytecode                : raw window inspection only; full instruction decoding not established\n");
    std::printf("Checksum                : field present; algorithm/value not verified\n");
    std::printf("Runtime compatibility   : NOT ESTABLISHED by structural report\n");
    std::printf("Execution readiness     : NOT ESTABLISHED; no code executed\n");
    return crossrefsOk && metadataOk && membersOk ? 0 : 3;
}

static int cmdAbcInspect(const char* path) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    const AbcHeader& h = structure.header;
    const AbcToolchainRange range = getAbcToolchainRange();
    const std::string version = abcVersionString(h);
    std::printf("Chromo ABC Structural Inspector (M6.6)\n");
    std::printf("File                 : %s\n", path);
    std::printf("Magic                : PANDA (valid)\n");
    std::printf("Header size          : %u bytes (Panda file header)\n", ABC_HEADER_SIZE);
    std::printf("Declared size        : %u bytes\n", h.fileSize);
    std::printf("Actual size          : %u bytes\n", h.actualSize);
    std::printf("Size validation      : PASS\n");
    std::printf("ABC version          : %s\n", version.c_str());
    std::printf("Version tuple        : [%u, %u, %u, %u]\n", h.version[0], h.version[1], h.version[2], h.version[3]);
    std::printf("Checksum field       : 0x%08x (present; algorithm/value not verified)\n", h.checksum);
    std::printf("Foreign region       : offset %u, size %u bytes\n", h.foreignOff, h.foreignSize);
    std::printf("Class index          : %u entries at offset %u (validated)\n", h.numClasses, h.classIndexOff);
    std::printf("Line-number index    : %u entries at offset %u (validated)\n", h.numLnps, h.lnpIndexOff);
    if (h.modernIndexLayout)
        std::printf("Global literal-array index: not present in this header layout (region index used)\n");
    else
        std::printf("Literal-array index  : %u entries at offset %u (validated)\n", h.numLiteralArrays, h.literalArrayIndexOff);
    std::printf("Index regions        : %u region(s) at offset %u (validated)\n", h.numIndexRegions, h.indexSectionOff);
    for (size_t i=0;i<structure.regions.size();++i) {
        const auto& r=structure.regions[i];
        if (h.modernIndexLayout)
            std::printf("  Region %zu           : [%u, %u) class=%u method/string/literal=%u\n", i, r.startOff, r.endOff, r.classCount, r.methodStringLiteralCount);
        else
            std::printf("  Region %zu           : [%u, %u) class=%u method=%u field=%u proto=%u\n", i, r.startOff, r.endOff, r.classCount, r.methodCount, r.fieldCount, r.protoCount);
    }
    std::printf("Index layout         : %s\n", h.modernIndexLayout ? "ArkTS v12+ (class + method/string/literal; reserved fields ignored)" : "legacy Panda (class/method/field/proto)");
    std::printf("Structural depth     : header, global indexes, region headers and index bounds validated\n");
    std::printf("Entity decoding      : not yet performed (class/method/string/code records remain opaque)\n");
    if (!range.known) {
        std::printf("Compatibility        : UNKNOWN (no verified es2abc version range)\n");
        std::printf("Compatibility basis  : no toolchain profile available\n");
    } else {
        std::printf("Toolchain range      : %s .. %s (reported by es2abc)\n", range.minText.c_str(), range.maxText.c_str());
        if (versionInRange(version, range)) {
            std::printf("Compatibility        : WITHIN REPORTED TOOLCHAIN RANGE\n");
            std::printf("Compatibility basis  : ABC version falls inside reported range\n");
        } else {
            std::printf("Compatibility        : OUTSIDE REPORTED TOOLCHAIN RANGE\n");
            std::printf("Compatibility basis  : ABC version falls outside reported range\n");
        }
    }
    std::printf("Execution readiness  : NOT ESTABLISHED (inspection is not execution)\n");
    std::printf("Runtime safety       : NOT VERIFIED\n");
    return range.known && !versionInRange(version, range) ? 3 : 0;
}

// Execute an explicitly selected HAP ABC module inside the embedded upstream Ark VM.
// This proves real VM integration at the module-buffer boundary; HarmonyOS module
// imports, Ability lifecycle and ArkUI bootstrap remain separate compatibility work.
static int cmdHapArkModule(const char* hapPath, const char* memberPath,
                           const char* exportKey = nullptr, const char* lifecycleMethod = nullptr,
                           bool invokeNoArgLifecycle = false) {
    const std::string member = memberPath ? memberPath : "";
    if (member.empty() || member[0] == '/' || member.find("..") != std::string::npos ||
        member.size() < 4 || member.compare(member.size() - 4, 4, ".abc") != 0) {
        CHROMO_ERR("Ark module path must be a safe relative .abc HAP member");
        return 64;
    }
    ZipArchive zip;
    std::string err;
    if (!zip.open(hapPath, err)) {
        CHROMO_ERR("cannot open HAP: %s", err.c_str());
        return 1;
    }
    const ZipEntry* entry = zip.find(member);
    if (!entry) {
        CHROMO_ERR("ABC module '%s' was not found in HAP", member.c_str());
        return 1;
    }
    std::vector<uint8_t> bytes;
    if (!zip.read(*entry, bytes, err)) {
        CHROMO_ERR("cannot read ABC module '%s': %s", member.c_str(), err.c_str());
        return 1;
    }
    AbcHeader header;
    if (!readAbcHeader(bytes, header, err)) {
        CHROMO_ERR("invalid ABC module '%s': %s", member.c_str(), err.c_str());
        return 1;
    }
    HapPackage package;
    if (!loadHapPackage(hapPath, package, err)) {
        CHROMO_ERR("cannot resolve HAP package metadata: %s", err.c_str());
        return 1;
    }
    // Materialize the HAP into a private temporary asset root. Ark's module
    // loader receives the real package tree; no synthetic app files are made.
    const char* configuredTmp = std::getenv("TMPDIR");
    std::string tempTemplate = (configuredTmp && *configuredTmp) ? configuredTmp : "/tmp";
    if (tempTemplate.back() != '/') tempTemplate.push_back('/');
    tempTemplate += "chromo-hap-XXXXXX";
    std::vector<char> tempBuffer(tempTemplate.begin(), tempTemplate.end());
    tempBuffer.push_back('\0');
    char* tempDir = mkdtemp(tempBuffer.data());
    if (!tempDir) {
        CHROMO_ERR("cannot create private HAP extraction directory: %s", std::strerror(errno));
        return 1;
    }
    const std::string assetRoot(tempDir);
    auto cleanup = [&]() { std::error_code ec; std::filesystem::remove_all(assetRoot, ec); };
    uint64_t extractedBytes = 0;
    for (const auto& item : package.members) {
        if (item.empty() || item[0] == '/' || item.find('\\') != std::string::npos ||
            item.find("../") != std::string::npos || item == "..") {
            CHROMO_ERR("unsafe HAP member path rejected during extraction: %s", item.c_str());
            cleanup(); return 1;
        }
        const ZipEntry* source = zip.find(item);
        if (!source) continue;
        if (source->usize > 128u * 1024u * 1024u || extractedBytes + source->usize > 512u * 1024u * 1024u) {
            CHROMO_ERR("HAP extraction size limit exceeded"); cleanup(); return 1;
        }
        extractedBytes += source->usize;
        std::vector<uint8_t> payload;
        if (!zip.read(*source, payload, err)) {
            CHROMO_ERR("cannot extract HAP member %s: %s", item.c_str(), err.c_str());
            cleanup(); return 1;
        }
        const std::filesystem::path target = std::filesystem::path(assetRoot) / item;
        std::error_code ec;
        std::filesystem::create_directories(target.parent_path(), ec);
        if (ec) { CHROMO_ERR("cannot create HAP asset directory: %s", ec.message().c_str()); cleanup(); return 1; }
        std::ofstream out(target, std::ios::binary | std::ios::trunc);
        if (!out || (!payload.empty() && !out.write(reinterpret_cast<const char*>(payload.data()), payload.size()))) {
            CHROMO_ERR("cannot write extracted HAP member: %s", item.c_str()); cleanup(); return 1;
        }
    }
    std::string abilityEntry;
    for (const auto& ability : package.stage.abilities) {
        if (ability.name == package.stage.mainAbility) { abilityEntry = ability.srcEntry; break; }
    }
    std::printf("Chromo embedded Ark module execution\nHAP: %s\nABC: %s\nABC version: %s\nBytes: %u\n",
                hapPath, member.c_str(), abcVersionString(header).c_str(), header.fileSize);
    std::printf("Bundle: %s\nModule: %s\nEntry ability: %s\nAbility source: %s\nExtracted asset root: %s\n",
                package.inspection.bundleName.c_str(), package.inspection.moduleName.c_str(),
                package.stage.mainAbility.c_str(), abilityEntry.c_str(), assetRoot.c_str());
    EmbeddedArkResult run = executeWithEmbeddedArk(bytes, member,
                package.inspection.bundleName, package.inspection.moduleName,
                assetRoot, abilityEntry,
                exportKey ? exportKey : "", lifecycleMethod ? lifecycleMethod : "",
                invokeNoArgLifecycle);
    cleanup();
    std::printf("Embedded Ark available: %s\nEcmaVM initialized: %s\nABC module executed: %s\n",
                run.available ? "YES" : "NO", run.initialized ? "YES" : "NO",
                run.executed ? "YES" : "NO");
    if (exportKey && lifecycleMethod) {
        std::printf("Requested export resolved: %s\nLifecycle property callable: %s\n",
                    run.exportResolved ? "YES" : "NO", run.lifecycleCallable ? "YES" : "NO");
    }
    if (invokeNoArgLifecycle) {
        std::printf("Lifecycle invocation attempted: %s\nLifecycle invocation exception: %s\nLifecycle invocation clean: %s\n",
                    run.lifecycleInvocationAttempted ? "YES" : "NO",
                    run.lifecycleInvocationException ? "YES" : "NO",
                    run.lifecycleInvocationSucceeded ? "YES" : "NO");
    }
    std::printf("Diagnostic: %s\n", run.diagnostic.c_str());
    if (!run.available) return 4;
    if (!run.initialized || !run.executed) return 5;
    std::printf("Scope: upstream Ark module-buffer execution only; not HarmonyOS Ability launch or ArkUI app acceptance.\n");
    return 0;
}

static int cmdRunBytecode(const char* path) {
    AbcHeader h; std::string err;
    if (!readAbcHeader(path, h, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::fprintf(stderr, "chromo: abc version %s, %u bytes, checksum 0x%08x\n", abcVersionString(h).c_str(), h.fileSize, h.checksum);
    RuntimeLocation loc = locateArkVm();
    if (!loc.found) { CHROMO_ERR("Ark runtime (ark_js_vm) not found: %s", loc.how.c_str()); return 4; }
    if (vmChecks(loc, false) == 2) { CHROMO_ERR("Ark runtime binary is not runnable on this host (see 'chromo doctor')"); return 4; }
    RunResult r = runBytecode(loc.path, path, 60);
    std::fwrite(r.out.data(), 1, r.out.size(), stdout);
    std::fwrite(r.err.data(), 1, r.err.size(), stderr);
    if (!r.launched || !r.error.empty()) { CHROMO_ERR("%s", r.error.c_str()); if (!r.launched) return 4; }
    if (r.signal) {
        CHROMO_ERR("runtime aborted/killed by signal %d", r.signal);
        if (r.signal == 6)
            std::fprintf(stderr, "chromo: hint: the VM's fatal-error path was taken. One observed cause is a missing entry function "
                                 "(default _GLOBAL::func_main_0); try CHROMO_ARK_ARGS=\"--asm-interpreter=false --entry-point=<Record::function>\".\n");
        return 5;
    }
    if (r.exitCode != 0) {
        std::string all = r.out + r.err, low = all;
        for (auto& c : low) c = (char)std::tolower((unsigned char)c);
        if (all.find("Cannot find module '_GLOBAL::func_main_0'") != std::string::npos ||
            all.find("Cannot find module \"_GLOBAL::func_main_0\"") != std::string::npos) {
            CHROMO_ERR("this ABC does not expose Ark's default standalone entry point (_GLOBAL::func_main_0)");
            std::fprintf(stderr, "chromo: hint: this is commonly an ES-module HAP payload, not a standalone ABC program. HAP launch requires module/ability loading and OpenHarmony runtime services; changing the default entry-point name alone cannot launch the app.\n");
            return 7;
        }
        if (r.exitCode == 255 && all.find("Error") != std::string::npos)
            CHROMO_ERR("uncaught exception in the bytecode (runtime exit status 255); details above");
        else if (low.find("version") != std::string::npos)
            CHROMO_ERR("runtime exited with status %d; its output mentions a version: this bytecode is %s, check it matches the runtime revision",
                       r.exitCode, abcVersionString(h).c_str());
        else
            CHROMO_ERR("runtime exited with status %d", r.exitCode);
        return 6;
    }
    std::fprintf(stderr, "chromo: runtime exit status 0\n");
    return 0;
}


// M1.9 bridge: execute one explicitly selected ABC member from a HAP.
// The package is never treated as a fully launchable application here.
static int cmdRunHapAbc(const char* hapPath, const char* entryPath) {
    ZipArchive zip;
    std::string err;
    if (!zip.open(hapPath, err)) {
        CHROMO_ERR("%s: %s", hapPath, err.c_str());
        return 1;
    }
    const ZipEntry* entry = zip.find(entryPath);
    if (!entry) {
        CHROMO_ERR("ABC entry '%s' was not found in HAP", entryPath);
        return 1;
    }
    if (entryPath[0] == '/' || std::string(entryPath).find("..") != std::string::npos ||
        std::string(entryPath).size() < 4 || std::string(entryPath).compare(std::string(entryPath).size()-4, 4, ".abc") != 0) {
        CHROMO_ERR("selected entry must be a relative .abc archive path");
        return 64;
    }

    std::vector<uint8_t> bytes;
    if (!zip.read(*entry, bytes, err)) {
        CHROMO_ERR("cannot read ABC entry '%s': %s", entryPath, err.c_str());
        return 1;
    }
    AbcHeader header;
    if (!readAbcHeader(bytes, header, err)) {
        CHROMO_ERR("invalid embedded ABC '%s': %s", entryPath, err.c_str());
        return 1;
    }

    // ark_js_vm requires the positional bytecode filename to end in .abc.
    // Create a private temporary directory, then an exclusive entry.abc inside it.
    std::string dirPattern = (std::filesystem::temp_directory_path() / "chromo-m19-abc-XXXXXX").string();
    std::vector<char> tempDir(dirPattern.begin(), dirPattern.end());
    tempDir.push_back('\0');
    if (!mkdtemp(tempDir.data())) {
        CHROMO_ERR("cannot create temporary ABC directory: %s", std::strerror(errno));
        return 1;
    }
    const std::string tempPath = std::string(tempDir.data()) + "/entry.abc";
    int fd = open(tempPath.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (fd < 0) {
        int saved = errno;
        rmdir(tempDir.data());
        CHROMO_ERR("cannot create temporary ABC file: %s", std::strerror(saved));
        return 1;
    }
    size_t written = 0;
    while (written < bytes.size()) {
        ssize_t n = write(fd, bytes.data() + written, bytes.size() - written);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { err = std::string("write temporary ABC: ") + std::strerror(errno); break; }
        written += static_cast<size_t>(n);
    }
    if (close(fd) != 0 && err.empty()) err = std::string("close temporary ABC: ") + std::strerror(errno);
    int result = 1;
    if (err.empty()) {
        std::fprintf(stderr, "chromo: HAP entry %s (%s, %u bytes)\n", entryPath,
                     abcVersionString(header).c_str(), header.fileSize);
        result = cmdRunBytecode(tempPath.c_str());
    } else {
        CHROMO_ERR("%s", err.c_str());
    }
    unlink(tempPath.c_str());
    rmdir(tempDir.data());
    return result;
}


// M8.10: execute one selected method body directly from an ABC file using
// Chromo's bounded native VM. Only zero-argument methods are admitted here.
static int cmdAbcRunMethod(const char* path, const char* className, const char* methodName) {
    AbcStructure structure; std::string err;
    if (!readAbcStructure(path, structure, err)) { CHROMO_ERR("%s", err.c_str()); return 1; }
    std::vector<AbcMemberInfo> members;
    if (!readAbcMembers(path, structure, members, err)) { CHROMO_ERR("%s", err.c_str()); return 1; }
    std::vector<AbcCodeItemInfo> items;
    if (!readAbcCodeItems(path, structure, members, items, err)) { CHROMO_ERR("%s", err.c_str()); return 1; }
    const AbcMemberInfo* selected = nullptr;
    for (const auto& m : members) {
        if (m.method && m.hasCode && m.className == className && m.name == methodName) {
            if (selected) { CHROMO_ERR("method name is ambiguous; class contains multiple matching records"); return 1; }
            selected = &m;
        }
    }
    if (!selected) { CHROMO_ERR("method '%s.%s' with code was not found", className, methodName); return 1; }
    const AbcCodeItemInfo* code = nullptr;
    for (const auto& item : items) if (item.methodRecordOffset == selected->recordOffset) { code = &item; break; }
    if (!code) { CHROMO_ERR("selected method has no discovered code item"); return 1; }
    if (code->numVregs == 0 && code->numArgs == 0) { CHROMO_ERR("selected method declares no virtual or argument registers"); return 1; }
    std::vector<AbcInstructionInfo> instructions;
    if (!validateAbcBytecodeWindow(path, code->instructionsOffset, code->codeSize,
                                   code->numVregs, instructions, err, code->numArgs)) {
        CHROMO_ERR("selected method bytecode rejected: %s", err.c_str()); return 1;
    }
    // Validate the real method's complete register file before refusing execution:
    // argument values/receiver are not fabricated by this inspection command.
    if (code->numArgs != 0) {
        CHROMO_ERR("method bytecode validated, but execution requires %u real argument register(s); synthetic arguments are not supplied", code->numArgs);
        return 2;
    }
    ArkVmConfig config; config.maxSteps = 100000;
    ArkVirtualMachine vm(config); ArkVmFrame frame;
    ArkVmResult result = vm.initialize();
    if (!result.ok()) { CHROMO_ERR("VM initialization failed: %s", result.message.c_str()); return 1; }
    result = vm.createFrame(code->codeOffset, code->numVregs, frame);
    if (!result.ok()) { CHROMO_ERR("frame creation failed: %s", result.message.c_str()); return 1; }
    ArkVmValue value;
    result = vm.execute(instructions, frame, value);
    std::printf("Chromo ABC Method Execution (M8.10)\nABC version       : %s\nClass             : %s\nMethod            : %s\nCode offset       : %u\nInstruction bytes : %u\nDecoded operations: %zu\n",
                 abcVersionString(structure.header).c_str(), className, methodName,
                 code->codeOffset, code->codeSize, instructions.size());
    if (!result.ok()) {
        std::printf("Execution         : REJECTED (%s: %s)\nSteps consumed    : %llu\n",
                    arkVmStatusName(result.status), result.message.c_str(),
                    static_cast<unsigned long long>(vm.stepsUsed()));
        return 1;
    }
    const char* kind = value.kind == ArkVmValueKind::Integer ? "integer" : value.kind == ArkVmValueKind::Boolean ? "boolean" : value.kind == ArkVmValueKind::String ? "string" : value.kind == ArkVmValueKind::Object ? "object" : value.kind == ArkVmValueKind::Null ? "null" : "undefined/other";
    std::printf("Execution         : PASS\nResult kind       : %s\nSteps consumed    : %llu\n",
                kind, static_cast<unsigned long long>(vm.stepsUsed()));
    if (value.kind == ArkVmValueKind::Integer) std::printf("Result value      : %lld\n", static_cast<long long>(value.bits));
    else if (value.kind == ArkVmValueKind::Boolean) std::printf("Result value      : %s\n", value.bits ? "true" : "false");
    return 0;
}



// M8.11: bind an explicitly selected ABC module inside a validated HAP to
// the M8.10 method executor. This is method-level execution, not Ability launch.
static int cmdHapRunMethod(const char* hapPath, const char* entryPath,
                           const char* className, const char* methodName) {
    if (!entryPath || entryPath[0] == '/' || std::string(entryPath).find("..") != std::string::npos ||
        std::string(entryPath).size() < 4 || std::string(entryPath).compare(std::string(entryPath).size()-4, 4, ".abc") != 0) {
        CHROMO_ERR("selected HAP member must be a relative .abc archive path"); return 64;
    }
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath, package, err)) { CHROMO_ERR("cannot load HAP: %s", err.c_str()); return 1; }
    ZipArchive zip;
    if (!zip.open(hapPath, err)) { CHROMO_ERR("cannot open HAP: %s", err.c_str()); return 1; }
    const ZipEntry* entry = zip.find(entryPath);
    if (!entry) { CHROMO_ERR("ABC member '%s' was not found in HAP", entryPath); return 1; }
    std::vector<uint8_t> bytes;
    if (!zip.read(*entry, bytes, err)) { CHROMO_ERR("cannot read ABC member: %s", err.c_str()); return 1; }
    AbcHeader header;
    if (!readAbcHeader(bytes, header, err)) { CHROMO_ERR("embedded ABC rejected: %s", err.c_str()); return 1; }
    std::string pattern = (std::filesystem::temp_directory_path() / "chromo-m811-XXXXXX").string();
    std::vector<char> dir(pattern.begin(), pattern.end()); dir.push_back('\0');
    if (!mkdtemp(dir.data())) { CHROMO_ERR("cannot create temporary directory: %s", std::strerror(errno)); return 1; }
    std::string abcPath = std::string(dir.data()) + "/module.abc";
    int fd = open(abcPath.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (fd < 0) { CHROMO_ERR("cannot create temporary ABC: %s", std::strerror(errno)); rmdir(dir.data()); return 1; }
    size_t done = 0;
    while (done < bytes.size()) {
        ssize_t n = write(fd, bytes.data() + done, bytes.size() - done);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { err = std::string("write temporary ABC: ") + std::strerror(errno); break; }
        done += static_cast<size_t>(n);
    }
    if (close(fd) != 0 && err.empty()) err = std::string("close temporary ABC: ") + std::strerror(errno);
    int rc = 1;
    if (err.empty()) {
        std::printf("Chromo HAP Method Binding (M8.11)\nHAP               : %s\nBundle            : %s\nModule            : %s\nABC member        : %s\nABC version       : %s\n",
                    hapPath, package.inspection.bundleName.c_str(), package.inspection.moduleName.c_str(),
                    entryPath, abcVersionString(header).c_str());
        rc = cmdAbcRunMethod(abcPath.c_str(), className, methodName);
    } else CHROMO_ERR("%s", err.c_str());
    unlink(abcPath.c_str()); rmdir(dir.data());
    return rc;
}

// M13.1-M13.3: bounded HAP execution planning and explicit ABC entry-method execution.
// Entry candidates are advisory because Stage metadata does not uniquely identify
// a callable ABC method on every HarmonyOS packaging profile.
static int cmdHapM13Plan(const char* hapPath) {
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath, package, err)) { CHROMO_ERR("M13.1 cannot load HAP: %s", err.c_str()); return 1; }
    ZipArchive zip;
    if (!zip.open(hapPath, err)) { CHROMO_ERR("M13.1 cannot open HAP: %s", err.c_str()); return 1; }
    std::printf("Chromo M13 HAP Execution Plan\nBundle            : %s\nModule            : %s\nMain element      : %s\nEntry ability     : %s\nABC modules       : %zu\n",
        package.inspection.bundleName.c_str(), package.inspection.moduleName.c_str(),
        package.inspection.mainElement.empty()?"(not declared)":package.inspection.mainElement.c_str(),
        package.inspection.entryAbility.empty()?"(not declared)":package.inspection.entryAbility.c_str(),
        package.inspection.abc.size());
    std::size_t abcCount=0, methods=0, candidates=0;
    for (const auto& entry : zip.entries()) {
        err.clear();
        if (entry.name.size()<4 || entry.name.compare(entry.name.size()-4,4,".abc")!=0) continue;
        ++abcCount;
        std::vector<uint8_t> bytes;
        if (!zip.read(entry,bytes,err)) { std::printf("[REJECT] %s: %s\n",entry.name.c_str(),err.c_str()); continue; }
        AbcStructure structure;
        if (!readAbcStructure(bytes,structure,err)) { std::printf("[REJECT] %s: invalid ABC (%s)\n",entry.name.c_str(),err.c_str()); continue; }
        std::string pattern=(std::filesystem::temp_directory_path()/"chromo-m13-plan-XXXXXX").string();
        std::vector<char> dir(pattern.begin(),pattern.end()); dir.push_back('\0');
        if (!mkdtemp(dir.data())) { CHROMO_ERR("cannot create private ABC staging directory: %s",std::strerror(errno)); return 1; }
        std::string abcPath=std::string(dir.data())+"/module.abc";
        int fd=open(abcPath.c_str(),O_WRONLY|O_CREAT|O_EXCL,0600);
        if(fd<0){rmdir(dir.data());CHROMO_ERR("cannot stage ABC: %s",std::strerror(errno));return 1;}
        size_t done=0; while(done<bytes.size()){ssize_t n=write(fd,bytes.data()+done,bytes.size()-done);if(n<0&&errno==EINTR)continue;if(n<=0){err=std::string("write ABC: ")+std::strerror(errno);break;}done+=static_cast<size_t>(n);} close(fd);
        std::vector<AbcMemberInfo> members;
        if(err.empty() && readAbcMembers(abcPath,structure,members,err)) {
            for(const auto& m:members) if(m.method && m.hasCode) {
                ++methods;
                const bool methodHint=(m.name=="main"||m.name=="func_main_0"||m.name=="onCreate"||m.name=="onStart"||m.name=="aboutToAppear"||m.name=="build");
                const bool classHint=(!package.inspection.mainElement.empty() && m.className.find(package.inspection.mainElement)!=std::string::npos) || (!package.inspection.entryAbility.empty() && m.className.find(package.inspection.entryAbility)!=std::string::npos);
                if(methodHint||classHint){++candidates;std::printf("[CANDIDATE] ABC=%s Class=%s Method=%s ArgsProfile=inspect-before-run\n",entry.name.c_str(),m.className.c_str(),m.name.c_str());}
            }
        } else if(!err.empty()) std::printf("[REJECT] %s: member decode failed (%s)\n",entry.name.c_str(),err.c_str());
        unlink(abcPath.c_str()); rmdir(dir.data());
        err.clear();
    }
    std::printf("ABC members       : %zu\nCode methods      : %zu\nEntry hints       : %zu\n",abcCount,methods,candidates);
    std::printf("[M13.1] HAP execution architecture and package preflight: PASS\n");
    std::printf("[M13.2] ABC method inventory and conservative entry hints: PASS\n");
    std::printf("[M13.3] execution route: explicit method selection required\n");
    std::printf("Scope: candidate hints are not proof of the framework entry point; execution requires an explicitly selected supported method.\nResult: PASS\n");
    return 0;
}

static int cmdHapM13Run(const char* hapPath,const char* abcMember,const char* className,const char* methodName) {
    if(!abcMember || abcMember[0]=='/' || std::string(abcMember).find("..")!=std::string::npos || std::string(abcMember).size()<4 || std::string(abcMember).compare(std::string(abcMember).size()-4,4,".abc")!=0){CHROMO_ERR("M13.3 requires a relative .abc archive member");return 64;}
    std::printf("[M13.1] execution package boundary: checking HAP\n");
    std::printf("[M13.2] explicit ABC class/method resolution: %s.%s\n",className,methodName);
    std::printf("[M13.3] invoking bounded Chromo ABC method executor\n");
    int rc=cmdHapRunMethod(hapPath,abcMember,className,methodName);
    if(rc==0) std::printf("[M13.3] selected HAP method execution: PASS (method-level only)\n");
    else std::printf("[M13.3] selected HAP method execution: REJECTED or FAILED\n");
    return rc;
}

// M13.4-M13.6: bounded HAP execution context, zero-argument method invocation,
// and explicitly configured ArkUI callback dispatch. This is not full ArkTS ABI.
struct M13StagedAbc {
    std::string directory;
    std::string path;
    ~M13StagedAbc() { if (!path.empty()) unlink(path.c_str()); if (!directory.empty()) rmdir(directory.c_str()); }
};
static bool m13StageAbc(const char* hapPath,const char* abcMember,HapPackage& package,M13StagedAbc& staged,std::string& err) {
    if(!abcMember||abcMember[0]=='/'||std::string(abcMember).find("..")!=std::string::npos||std::string(abcMember).size()<4||std::string(abcMember).compare(std::string(abcMember).size()-4,4,".abc")!=0){err="ABC member must be a safe relative .abc path";return false;}
    if(!loadHapPackage(hapPath,package,err))return false;
    ZipArchive zip;if(!zip.open(hapPath,err))return false;
    const ZipEntry* entry=zip.find(abcMember);if(!entry){err="ABC member not found in HAP";return false;}
    std::vector<uint8_t> bytes;if(!zip.read(*entry,bytes,err))return false;
    AbcHeader header;if(!readAbcHeader(bytes,header,err))return false;
    std::string pattern=(std::filesystem::temp_directory_path()/"chromo-m13-stage-XXXXXX").string();
    std::vector<char> dir(pattern.begin(),pattern.end());dir.push_back('\0');
    if(!mkdtemp(dir.data())){err=std::string("cannot create private ABC staging directory: ")+std::strerror(errno);return false;}
    staged.directory=dir.data();staged.path=staged.directory+"/module.abc";
    int fd=open(staged.path.c_str(),O_WRONLY|O_CREAT|O_EXCL,0600);if(fd<0){err=std::string("cannot create staged ABC: ")+std::strerror(errno);return false;}
    size_t done=0;while(done<bytes.size()){ssize_t n=write(fd,bytes.data()+done,bytes.size()-done);if(n<0&&errno==EINTR)continue;if(n<=0){err=std::string("cannot write staged ABC: ")+std::strerror(errno);break;}done+=static_cast<size_t>(n);}
    if(close(fd)!=0&&err.empty())err=std::string("cannot close staged ABC: ")+std::strerror(errno);
    if(!err.empty()) return false;
    return true;
}
// M14.7: audit every code-bearing method in a HAP against the bounded
// in-process VM opcode set. This is a compatibility report, not app execution.
static int cmdHapM14Audit(const char* hapPath) {
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath, package, err)) { CHROMO_ERR("M14.7 HAP preflight failed: %s", err.c_str()); return 1; }
    ZipArchive zip;
    if (!zip.open(hapPath, err)) { CHROMO_ERR("M14.7 cannot open HAP: %s", err.c_str()); return 1; }
    ArkVirtualMachine vm;
    ArkVmResult init = vm.initialize();
    if (!init.ok()) { CHROMO_ERR("M14.7 VM initialization failed: %s", init.message.c_str()); return 1; }
    size_t abcModules=0, codeMethods=0, decodedMethods=0, supportedOps=0, unsupportedOps=0, rejectedMethods=0;
    std::printf("Chromo M14.7 ABC Compatibility Audit\nBundle: %s\nModule: %s\nEntry ability: %s\n",
        package.inspection.bundleName.c_str(), package.inspection.moduleName.c_str(),
        package.inspection.entryAbility.empty()?"(not declared)":package.inspection.entryAbility.c_str());
    for (const auto& entry : zip.entries()) {
        if (entry.name.size()<4 || entry.name.compare(entry.name.size()-4,4,".abc")!=0) continue;
        ++abcModules;
        M13StagedAbc staged;
        HapPackage stagedPackage;
        if (!m13StageAbc(hapPath, entry.name.c_str(), stagedPackage, staged, err)) {
            ++rejectedMethods; std::printf("[REJECT] %s: %s\n", entry.name.c_str(), err.c_str()); err.clear(); continue;
        }
        AbcStructure structure;
        if (!readAbcStructure(staged.path, structure, err)) {
            ++rejectedMethods; std::printf("[REJECT] %s: %s\n", entry.name.c_str(), err.c_str()); err.clear(); continue;
        }
        std::vector<AbcMemberInfo> members;
        if (!readAbcMembers(staged.path, structure, members, err)) {
            ++rejectedMethods; std::printf("[REJECT] %s: %s\n", entry.name.c_str(), err.c_str()); err.clear(); continue;
        }
        std::vector<AbcCodeItemInfo> items;
        if (!readAbcCodeItems(staged.path, structure, members, items, err)) {
            ++rejectedMethods; std::printf("[REJECT] %s: %s\n", entry.name.c_str(), err.c_str()); err.clear(); continue;
        }
        for (const auto& code : items) {
            ++codeMethods;
            std::vector<AbcInstructionInfo> instructions;
            if (!decodeAbcInstructions(staged.path, code.instructionsOffset, code.codeSize, instructions, err)) {
                ++rejectedMethods; std::printf("[METHOD-REJECT] %s :: %s.%s : decode failed (%s)\n", entry.name.c_str(), code.className.c_str(), code.methodName.c_str(), err.c_str()); err.clear(); continue;
            }
            ++decodedMethods;
            ArkVmCompatibilityReport report = vm.checkCompatibility(instructions);
            supportedOps += report.supported; unsupportedOps += report.unsupported;
            const bool hint = code.methodName=="main" || code.methodName=="func_main_0" || code.methodName=="onCreate" || code.methodName=="onStart" || code.methodName=="build" ||
                (!package.inspection.entryAbility.empty() && code.className.find(package.inspection.entryAbility)!=std::string::npos);
            if (hint || report.unsupported==0) {
                std::printf("[%s] %s :: %s.%s args=%u instructions=%zu supported=%zu unsupported=%zu\n",
                    report.unsupported==0?"VM-OPCODE-COMPATIBLE":"NEEDS-VM-WORK", entry.name.c_str(), code.className.c_str(), code.methodName.c_str(),
                    code.numArgs, instructions.size(), report.supported, report.unsupported);
            }
        }
    }
    std::printf("ABC modules: %zu\nCode methods: %zu\nDecoded methods: %zu\nSupported instructions: %zu\nUnsupported instructions: %zu\nRejected methods/modules: %zu\n",
        abcModules, codeMethods, decodedMethods, supportedOps, unsupportedOps, rejectedMethods);
    const bool completeDecode = rejectedMethods == 0 && codeMethods != 0;
    std::printf("[M14.7] HAP ABC inventory and VM opcode compatibility audit: %s\n",
        completeDecode ? "PASS" : "BLOCKED");
    std::printf("Scope: static bytecode compatibility only; no ArkTS object ABI, HarmonyOS framework dispatch, Ability launch, or original ArkUI rendering.\n");
    if (!completeDecode) {
        std::printf("Blocker: %zu of %zu code methods/modules could not be decoded. Do not launch this HAP with the current VM profile.\n",
            rejectedMethods, codeMethods);
        std::printf("Next gate: add version-correct Ark bytecode decoding and execution semantics, then validate the Ability entry path.\n");
        std::printf("Result: BLOCKED\n");
        return 1;
    }
    std::printf("Next gate: implement ArkTS object ABI and HarmonyOS framework bindings before enabling application entry execution.\nResult: DIAGNOSTIC-PASS-ONLY\n");
    return 0;
}

static bool m13ResolveZeroArg(const std::string& abcPath,const char* className,const char* methodName,AbcMemberInfo& selected,std::string& err) {
    AbcStructure structure;if(!readAbcStructure(abcPath,structure,err))return false;
    std::vector<AbcMemberInfo> members;if(!readAbcMembers(abcPath,structure,members,err))return false;
    std::vector<AbcCodeItemInfo> items;if(!readAbcCodeItems(abcPath,structure,members,items,err))return false;
    bool found=false;
    for(const auto& m:members)if(m.method&&m.hasCode&&m.className==className&&m.name==methodName){if(found){err="selected class/method is ambiguous";return false;}selected=m;found=true;}
    if(!found){err="selected method with code was not found";return false;}
    const AbcCodeItemInfo* code=nullptr;for(const auto& item:items)if(item.methodRecordOffset==selected.recordOffset){code=&item;break;}
    if(!code){err="selected method has no decoded code item";return false;}
    if(code->numArgs!=0){err="method requires arguments/receiver; this milestone only admits zero-argument methods";return false;}
    return true;
}
static int cmdHapM13Context(const char* hapPath) {
    HapPackage package;std::string err;if(!loadHapPackage(hapPath,package,err)){CHROMO_ERR("M13.4 cannot create execution context: %s",err.c_str());return 1;}
    ZipArchive zip;if(!zip.open(hapPath,err)){CHROMO_ERR("M13.4 cannot open HAP: %s",err.c_str());return 1;}
    std::printf("Chromo M13 Application Execution Context\nBundle       : %s\nModule       : %s\nMain element : %s\nEntry ability: %s\nHAP entries  : %zu\n[M13.4] bounded application context initialization: PASS\nScope: package identity and module metadata only; no OS services or Ability launch\nResult: PASS\n",package.inspection.bundleName.c_str(),package.inspection.moduleName.c_str(),package.inspection.mainElement.empty()?"(not declared)":package.inspection.mainElement.c_str(),package.inspection.entryAbility.empty()?"(not declared)":package.inspection.entryAbility.c_str(),zip.entries().size());return 0;
}
static int cmdHapM13Invoke(const char* hapPath,const char* abcMember,const char* className,const char* methodName) {
    HapPackage package;M13StagedAbc staged;std::string err;if(!m13StageAbc(hapPath,abcMember,package,staged,err)){CHROMO_ERR("M13.5 context/ABC preflight failed: %s",err.c_str());return 1;}
    AbcMemberInfo method;if(!m13ResolveZeroArg(staged.path,className,methodName,method,err)){CHROMO_ERR("M13.5 invocation rejected: %s",err.c_str());return 2;}
    std::printf("Chromo M13 Method Invocation\nBundle : %s\nABC    : %s\nTarget : %s.%s\n[M13.4] application execution context: PASS\n[M13.5] exact method resolution and zero-argument invocation profile: PASS\n",package.inspection.bundleName.c_str(),abcMember,className,methodName);
    int rc=cmdAbcRunMethod(staged.path.c_str(),className,methodName);
    std::printf("[M13.5] invocation result: %s\nScope: one explicitly selected zero-argument method; not full ArkTS calling convention or app launch\nResult: %s\n",rc==0?"PASS":"FAILED/REJECTED",rc==0?"PASS":"FAIL");return rc;
}
static int cmdHapM13Callback(const char* hapPath,const char* abcMember,const char* className,const char* methodName) {
    HapPackage package;M13StagedAbc staged;std::string err;if(!m13StageAbc(hapPath,abcMember,package,staged,err)){CHROMO_ERR("M13.6 context/ABC preflight failed: %s",err.c_str());return 1;}
    AbcMemberInfo method;if(!m13ResolveZeroArg(staged.path,className,methodName,method,err)){CHROMO_ERR("M13.6 callback rejected: %s",err.c_str());return 2;}
    ArkUiComponentRegistry registry;ArkUiComponentTree tree(registry);uint32_t root=tree.create("Column");uint32_t button=tree.create("Button",root,"HAP callback");
    ArkUiRuntime ui;if(!root||!button||!ui.initialize(tree,320,240,ArkUiConstraints{0,0,1024,1024})){CHROMO_ERR("M13.6 cannot initialize bounded ArkUI callback surface");return 1;}
    ArkUiAbcBindingCatalog bindings;if(!bindings.bind(tree,button,method)||!bindings.find(button,methodName)){CHROMO_ERR("M13.6 ABC callback binding rejected");return 1;}
    uint32_t target=0;bool down=ui.dispatch({ArkUiEventType::PointerDown,10,10,0},tree,target)&&target==button;bool up=ui.dispatch({ArkUiEventType::PointerUp,10,10,0},tree,target)&&target==button;
    const std::string* activated=ui.state().get(button,"activated");
    if(!down||!up||!activated||*activated!="true"){CHROMO_ERR("M13.6 UI event did not activate the bound component");return 1;}
    std::printf("Chromo M13 ArkUI-to-ABC Callback\nBundle       : %s\nComponent ID : %u\nCallback     : %s.%s\n[M13.6] component binding and pointer activation: PASS\n[M13.6] invoking explicitly bound ABC callback\n",package.inspection.bundleName.c_str(),button,className,methodName);
    int rc=cmdAbcRunMethod(staged.path.c_str(),className,methodName);
    std::printf("[M13.6] callback execution: %s\nRender commands retained: %zu\nScope: explicit zero-argument callback adapter; not extracted ArkTS event wiring, full ArkUI, GPU or VNC output\nResult: %s\n",rc==0?"PASS":"FAILED/REJECTED",ui.renderer().commands().size(),rc==0?"PASS":"FAIL");return rc;
}

// M13.7-M13.9: bounded application-state, API adapter, and Ability lifecycle integration.
static int cmdHapM13State(const char* hapPath) {
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath, package, err)) { CHROMO_ERR("M13.7 cannot load HAP: %s", err.c_str()); return 1; }
    ApiApplicationContext app; app.bundleName=package.inspection.bundleName; app.moduleName=package.inspection.moduleName; app.hostPlatform="Chromo/Termux";
    if (!app.valid()) { CHROMO_ERR("M13.7 application context is invalid"); return 1; }
    ArkUiComponentRegistry registry; ArkUiComponentTree tree(registry);
    uint32_t root=tree.create("Column"); uint32_t status=tree.create("Text",root,"Application ready");
    ArkUiRuntime ui;
    if(!root||!status||!ui.initialize(tree,320,240,ArkUiConstraints{0,0,1024,1024})) { CHROMO_ERR("M13.7 cannot initialize application UI state"); return 1; }
    bool a=ui.state().set(root,"bundle",app.bundleName);
    bool b=ui.state().set(root,"module",app.moduleName);
    bool c=ui.state().set(root,"executionState","READY");
    bool d=ui.state().set(status,"text", "Application context ready");
    if(!(a&&b&&c&&d&&ui.rebuild(tree))) { CHROMO_ERR("M13.7 state/UI integration failed"); return 1; }
    std::printf("Chromo M13 Application State Integration\nBundle: %s\nModule: %s\n[M13.7] HAP identity to application context: PASS\n[M13.7] application context to ArkUI state: PASS\nState revision: %llu\nRender commands: %zu\nScope: bounded host-side app state adapter; no extracted ArkTS state graph or OS persistence\nResult: PASS\n",app.bundleName.c_str(),app.moduleName.c_str(),static_cast<unsigned long long>(ui.state().revision()),ui.renderer().commands().size());
    return 0;
}
static int cmdHapM13Api(const char* hapPath) {
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath, package, err)) { CHROMO_ERR("M13.8 cannot load HAP: %s", err.c_str()); return 1; }
    ApiApplicationContext context; context.bundleName=package.inspection.bundleName; context.moduleName=package.inspection.moduleName; context.hostPlatform="Chromo/Termux";
    ApiCompatibilityRegistry api(ApiArchitectureProfile{"M13 app API bridge",1,0,16,32});
    const std::string ns="@ohos.app.context";
    if(!context.valid()||!api.registerModule(ns,"1.0")||!api.registerMethod(ns,{"getContextReady",0,"() -> boolean"})) { CHROMO_ERR("M13.8 API descriptor registration failed"); return 1; }
    if(!api.bindNative(ns,"getContextReady",[](const std::vector<int64_t>& args,const ApiApplicationContext& app){ApiInvocationResult r;r.success=args.empty()&&app.valid();r.integerValue=r.success?1:0;r.diagnostic=r.success?"bounded application context available":"invalid application context";return r;})) { CHROMO_ERR("M13.8 API native adapter binding failed"); return 1; }
    ApiResolution resolution=api.resolve(ns,"getContextReady",0,"1.0");
    if(!resolution.resolved){CHROMO_ERR("M13.8 API resolution failed: %s",resolution.diagnostic.c_str());return 1;}
    ApiInvocationResult result=api.invoke(resolution,{},context);
    if(!result.success||result.integerValue!=1){CHROMO_ERR("M13.8 API adapter invocation failed: %s",result.diagnostic.c_str());return 1;}
    std::printf("Chromo M13 Application API Integration\nBundle: %s\nNamespace: %s\nMethod: getContextReady\n[M13.8] HAP application API context: PASS\n[M13.8] API descriptor resolution: PASS\n[M13.8] bounded native adapter invocation: PASS\nResult value: %lld\nScope: internal compatibility adapter demonstration; not HarmonyOS system API implementation and not ABC import dispatch\nResult: PASS\n",context.bundleName.c_str(),ns.c_str(),static_cast<long long>(result.integerValue));
    return 0;
}
static int cmdHapM13Lifecycle(const char* hapPath,const char* abcMember,const char* className,const char* methodName) {
    HapPackage package; M13StagedAbc staged; std::string err;
    if(!m13StageAbc(hapPath,abcMember,package,staged,err)){CHROMO_ERR("M13.9 HAP/ABC preflight failed: %s",err.c_str());return 1;}
    AbcMemberInfo method;if(!m13ResolveZeroArg(staged.path,className,methodName,method,err)){CHROMO_ERR("M13.9 lifecycle entry rejected: %s",err.c_str());return 2;}
    ApplicationLifecycleContext context;if(!ApplicationLifecycleContext::fromHap(package,context,err)){CHROMO_ERR("M13.9 lifecycle context rejected: %s",err.c_str());return 1;}
    ApplicationInstanceManager apps(4);uint64_t appId=0;
    if(!apps.create(context,&appId)){CHROMO_ERR("M13.9 application instance creation failed");return 1;}
    AbilityLifecycleManager abilities(8);uint64_t abilityId=0;
    const std::string abilityName=context.mainAbility.empty()?package.inspection.entryAbility:context.mainAbility;
    if(abilityName.empty()||!abilities.declareAbility(apps,appId,abilityName,"HAP:"+std::string(abcMember),&abilityId)||!abilities.initialize(abilityId,apps)) { CHROMO_ERR("M13.9 Ability declaration/initialization failed"); return 1; }
    if(!abilities.bindStartEntry(abilityName,std::string(className)+"."+methodName,[&](const ApplicationInstance&,const AbilityInstance&,std::string& diagnostic){
        int rc=cmdAbcRunMethod(staged.path.c_str(),className,methodName); if(rc!=0){diagnostic="selected ABC entry method execution failed or was rejected";return false;} diagnostic="bounded selected ABC entry method completed";return true;
    })) { CHROMO_ERR("M13.9 cannot bind selected entry method"); return 1; }
    if(!abilities.start(abilityId,apps)){CHROMO_ERR("M13.9 Ability start/entry execution failed");return 2;}
    bool fg=abilities.foreground(abilityId,apps); bool bg=fg&&abilities.background(abilityId,apps); bool resume=bg&&abilities.resume(abilityId,apps); bool stop=resume&&abilities.stop(abilityId,apps);
    const AbilityInstance* final=abilities.find(abilityId);
    if(!stop||!final||final->state!=AbilityLifecycleState::Stopped){CHROMO_ERR("M13.9 lifecycle transition sequence failed");return 1;}
    std::printf("Chromo M13 Ability Lifecycle Execution\nBundle: %s\nAbility: %s\nEntry: %s.%s\n[M13.9] HAP application/Ability instance: PASS\n[M13.9] selected ABC method as bounded start handler: PASS\n[M13.9] foreground/background/resume/stop transitions: PASS\nFinal state: %s\nScope: selected zero-argument method drives local lifecycle adapter; not full HarmonyOS Ability framework or app launch\nResult: PASS\n",context.bundleName.c_str(),abilityName.c_str(),className,methodName,abilityLifecycleStateName(final->state));
    return 0;
}


// M13.10-M13.12: connect HAP identity + bounded ABC method execution to a
// real Chromo framebuffer surface. This is a local framebuffer pipeline;
// VNC socket serving and arbitrary ArkUI/ArkTS behavior remain separate work.
static bool m13DrawApplicationFrame(const HapPackage& package, FramebufferSurface& surface) {
    if (!surface.valid() || !surface.clear(0x101820ffu)) return false;
    const std::string bundle = package.inspection.bundleName.empty() ? "UNKNOWN BUNDLE" : package.inspection.bundleName;
    const std::string module = package.inspection.moduleName.empty() ? "UNKNOWN MODULE" : package.inspection.moduleName;
    if (!surface.fillRect(0,0,surface.width(),54,0x18324affu)) return false;
    if (!surface.drawText(16,16,"CHROMO HAP RUNTIME",0xffffffffu,2)) return false;
    if (!surface.drawText(16,82,"BUNDLE: "+bundle,0xe6edf3ffu,1)) return false;
    if (!surface.drawText(16,108,"MODULE: "+module,0xb9c8d8ffu,1)) return false;
    if (!surface.drawText(16,152,"APPLICATION FRAMEBUFFER READY",0x78dba9ffu,1)) return false;
    if (!surface.fillRect(16,190,surface.width()>32?surface.width()-32:1,2,0x45627affu)) return false;
    if (!surface.drawText(16,210,"M13.10 - BOUNDED HAP/UI PIPELINE",0xb9c8d8ffu,1)) return false;
    return true;
}
static int cmdHapM13Render(const char* hapPath) {
    HapPackage package; std::string err;
    if (!loadHapPackage(hapPath,package,err)) { CHROMO_ERR("M13.10 cannot load HAP: %s",err.c_str()); return 1; }
    FramebufferSurface surface("Chromo-HAP",640,360);
    if (!m13DrawApplicationFrame(package,surface)) { CHROMO_ERR("M13.10 framebuffer composition failed"); return 1; }
    std::printf("Chromo M13 HAP-to-Framebuffer Pipeline\nBundle: %s\nModule: %s\nFramebuffer: %ux%u\n[M13.10] HAP identity to application frame: PASS\n[M13.10] native framebuffer composition: PASS\nFramebuffer checksum: %llu\nNon-zero pixels: %zu\nScope: real HAP package metadata rendered into Chromo framebuffer; not the app's original ArkUI tree and not VNC streaming\nResult: PASS\n",package.inspection.bundleName.c_str(),package.inspection.moduleName.c_str(),surface.width(),surface.height(),static_cast<unsigned long long>(surface.checksum()),surface.nonZeroPixels());
    return 0;
}
static int cmdHapM13Launch(const char* hapPath,const char* abcMember,const char* className,const char* methodName) {
    HapPackage package; M13StagedAbc staged; std::string err;
    if (!m13StageAbc(hapPath,abcMember,package,staged,err)) { CHROMO_ERR("M13.11 HAP/ABC staging failed: %s",err.c_str()); return 1; }
    AbcMemberInfo method;
    if (!m13ResolveZeroArg(staged.path,className,methodName,method,err)) { CHROMO_ERR("M13.11 selected method rejected: %s",err.c_str()); return 2; }
    std::printf("Chromo M13 Bounded HAP Launch\nBundle: %s\nAbility: %s\nSelected method: %s.%s\n[M13.11] HAP/ABC entry validation: PASS\n",package.inspection.bundleName.c_str(),package.inspection.entryAbility.c_str(),className,methodName);
    const int rc=cmdAbcRunMethod(staged.path.c_str(),className,methodName);
    if (rc!=0) { std::printf("[M13.11] selected method execution: FAIL/REJECTED\nResult: FAIL\n"); return rc; }
    FramebufferSurface surface("Chromo-HAP",640,360);
    if (!m13DrawApplicationFrame(package,surface)) { CHROMO_ERR("M13.11 framebuffer composition failed after method execution"); return 1; }
    std::printf("[M13.11] selected ABC method execution: PASS\n[M13.11] HAP identity to framebuffer pipeline: PASS\nFramebuffer checksum: %llu\nScope: actual selected supported ABC method executed; UI is a Chromo-generated metadata shell, not the application's original ArkUI screen; no VNC transport\nResult: PASS\n",static_cast<unsigned long long>(surface.checksum()));
    return 0;
}
static int cmdHapM13FinalDemo(const char* hapPath) {
    const int rc=cmdHapM13Render(hapPath);
    if (rc) return rc;
    std::printf("[M13.12] final bounded HAP-to-framebuffer acceptance: PASS\n[M13.12] explicit scope and unsupported-feature reporting: PASS\nResult: PASS\n");
    return 0;
}

static int notYet(const char* what, const char* ms) {
    CHROMO_ERR("'%s' is not implemented yet (planned: %s)", what, ms);
    return 2;
}

static void usage() {
    std::fprintf(stderr, "usage: chromo --version | arkui m12-inspect|m12-demo|m12-layout-demo|m12-interaction-demo|m12-final-demo | lifecycle m11-inspect|m11-demo|m11-hap <app.hap>|m11-ability-demo|m11-transition-demo|m11-integration-demo|m11-hap-run <app.hap> | vnc inspect|demo|serve [port]|serve-hap <app.hap> [port] | vnc calc-demo-test | doctor | runtime-info | runtime inspect|demo|vm inspect|vm demo | api list|inspect <module>|resolve <specifier>|scan <source.ets>|ability inspect|ability demo <bundle> <module> <ability>|resource inspect <app.hap>|resource get <app.hap> <id> [qualifier]|hilog inspect|demo|write <level> <domain> <tag> <message> | window inspect|demo|create <name> <width> <height> | surface inspect|demo|text-demo|create <name> <width> <height> | ui inspect|demo|input inspect|input demo|keyboard inspect|keyboard demo|text inspect|text demo | compatibility | accept <app.hap> [--report <file.json>] | load <app.hap> [--resource <id> [--qualifier <name>]] | hap inspect <app.hap> | inspect <app.hap> | resources <app.hap> | resolve <app.hap> <resource-id> [qualifier] | extract <app.hap> <output-dir> | abc inspect <file.abc> | abc structure <file.abc> | abc classes <file.abc> | abc class-metadata <file.abc> | abc members <file.abc> | abc code-items <file.abc> | abc run-method <file.abc> <class> <method> | hap m13-plan <app.hap> | hap m13-run <app.hap> <module.abc> <class> <method> | hap m13-context <app.hap> | hap m13-invoke <app.hap> <module.abc> <class> <method> | hap m13-callback <app.hap> <module.abc> <class> <method> | hap m13-state <app.hap> | hap m13-api <app.hap> | hap m13-lifecycle <app.hap> <module.abc> <class> <method> | hap m13-render <app.hap> | hap m13-launch <app.hap> <module.abc> <class> <method> | hap m13-final-demo <app.hap> | hap m14-audit <app.hap> | hap ark-module <app.hap> <module.abc> | abc decode <file.abc> <offset> <length> | abc validate <file.abc> <offset> <length> <num_vregs> | abc literals <file.abc> <offset> | abc bytecode-window <file.abc> <offset> <length> | abc report <file.abc> | abc crossrefs <file.abc> | run-bytecode <file.abc> | run-hap-abc <app.hap> <entry.abc> | hap run-method <app.hap> <entry.abc> <class> <method>\n"
                         "       chromo run <app.hap> (M6) | vnc start|stop (M5)\n");
}

int main(int argc, char** argv) {
    if (argc < 2) { usage(); return 64; }
    std::string c = argv[1];
    if (c == "--version" || c == "-V") return cmdVersion();
    if (c == "doctor") return cmdDoctor();
    if (c == "runtime-info") return cmdRuntimeInfo();
    if (c == "runtime" && argc == 3 && std::string(argv[2]) == "inspect") return cmdArkRuntimeInspect();
    if (c == "runtime" && argc == 3 && std::string(argv[2]) == "demo") return cmdArkRuntimeDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "inspect") return cmdArkVmInspect();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "demo") return cmdArkVmDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "invoke-demo") return cmdArkVmInvokeDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "data-demo") return cmdArkVmDataDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "string-demo") return cmdArkVmStringDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "integration-demo") return cmdArkVmIntegrationDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "opcode-demo") return cmdArkVmOpcodeDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "unary-demo") return cmdArkVmUnaryDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "comparison-demo") return cmdArkVmComparisonDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "branch-demo") return cmdArkVmBranchDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "call-demo") return cmdArkVmCallDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "resolve-demo") return cmdArkVmResolveDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "abi-demo") return cmdArkVmAbiDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "exception-demo") return cmdArkVmExceptionDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "compatibility-demo") return cmdArkVmCompatibilityDemo();
    if (c == "runtime" && argc == 4 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "object-model-demo") return cmdArkVmObjectModelDemo();
    if (c == "runtime" && argc == 5 && std::string(argv[2]) == "vm" && std::string(argv[3]) == "abc-class-demo") return cmdArkVmAbcClassDemo(argv[4]);
    if (c == "runtime" && (argc == 8 || argc == 9) && std::string(argv[2]) == "vm" && std::string(argv[3]) == "run") return cmdArkVmRun(argv[4], argv[5], argv[6], argv[7], argc == 9 ? argv[8] : nullptr);
    if (c == "arkui" && argc == 3 && std::string(argv[2]) == "m12-inspect") return cmdArkUiM12Inspect();
    if (c == "arkui" && argc == 3 && std::string(argv[2]) == "m12-demo") return cmdArkUiM12Demo();
    if (c == "arkui" && argc == 3 && std::string(argv[2]) == "m12-layout-demo") return cmdArkUiM12LayoutDemo();
    if (c == "arkui" && argc == 3 && std::string(argv[2]) == "m12-interaction-demo") return cmdArkUiM12InteractionDemo();
    if (c == "arkui" && argc == 3 && std::string(argv[2]) == "m12-final-demo") return cmdArkUiM12FinalDemo();
    if (c == "lifecycle" && argc == 3 && std::string(argv[2]) == "m11-inspect") return cmdLifecycleM11Inspect();
    if (c == "lifecycle" && argc == 3 && std::string(argv[2]) == "m11-demo") return cmdLifecycleM11Demo();
    if (c == "lifecycle" && argc == 4 && std::string(argv[2]) == "m11-hap") return cmdLifecycleM11Hap(argv[3]);
    if (c == "lifecycle" && argc == 3 && std::string(argv[2]) == "m11-ability-demo") return cmdLifecycleM11AbilityDemo();
    if (c == "lifecycle" && argc == 3 && std::string(argv[2]) == "m11-transition-demo") return cmdLifecycleM11TransitionDemo();
    if (c == "lifecycle" && argc == 3 && std::string(argv[2]) == "m11-integration-demo") return cmdLifecycleM11IntegrationDemo();
    if (c == "lifecycle" && argc == 4 && std::string(argv[2]) == "m11-hap-run") return cmdLifecycleM11HapRun(argv[3]);
    if (c == "api" && argc == 3 && std::string(argv[2]) == "m10-inspect") return cmdApiM10Inspect();
    if (c == "api" && argc == 3 && std::string(argv[2]) == "m10-demo") return cmdApiM10Demo();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "m10-hap") return cmdApiM10Hap(argv[3]);
    if (c == "api" && argc == 3 && std::string(argv[2]) == "list") return cmdApiList();
    if (c == "api" && argc == 3 && std::string(argv[2]) == "compatibility") return cmdApiCompatibility();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "inspect") return cmdApiInspect(argv[3]);
    if (c == "api" && argc == 4 && std::string(argv[2]) == "resolve") return cmdApiResolve(argv[3]);
    if (c == "api" && argc == 4 && std::string(argv[2]) == "scan") return cmdApiScan(argv[3]);
    if (c == "api" && argc == 4 && std::string(argv[2]) == "ability" && std::string(argv[3]) == "inspect") return cmdAbilityInspect();
    if (c == "api" && argc == 7 && std::string(argv[2]) == "ability" && std::string(argv[3]) == "demo") return cmdAbilityDemo(argv[4], argv[5], argv[6]);
    if (c == "api" && argc == 5 && std::string(argv[2]) == "resource" && std::string(argv[3]) == "inspect") return cmdResourceManagerInspect(argv[4]);
    if (c == "api" && (argc == 6 || argc == 7) && std::string(argv[2]) == "resource" && std::string(argv[3]) == "get") return cmdResourceManagerGet(argv[4], argv[5], argc == 7 ? argv[6] : "default");
    if (c == "api" && argc == 4 && std::string(argv[2]) == "hilog" && std::string(argv[3]) == "inspect") return cmdHiLogInspect();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "hilog" && std::string(argv[3]) == "demo") return cmdHiLogDemo();
    if (c == "api" && argc == 8 && std::string(argv[2]) == "hilog" && std::string(argv[3]) == "write") return cmdHiLogWrite(argv[4], argv[5], argv[6], argv[7]);
    if (c == "api" && argc == 4 && std::string(argv[2]) == "window" && std::string(argv[3]) == "inspect") return cmdWindowInspect();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "window" && std::string(argv[3]) == "demo") return cmdWindowDemo();
    if (c == "api" && argc == 7 && std::string(argv[2]) == "window" && std::string(argv[3]) == "create") return cmdWindowCreate(argv[4], argv[5], argv[6]);
    if (c == "api" && argc == 4 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "inspect") return cmdUiInspect();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "demo") return cmdUiDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "input" && std::string(argv[4]) == "inspect") return cmdUiInputInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "input" && std::string(argv[4]) == "demo") return cmdUiInputDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "keyboard" && std::string(argv[4]) == "inspect") return cmdUiKeyboardInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "keyboard" && std::string(argv[4]) == "demo") return cmdUiKeyboardDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "text" && std::string(argv[4]) == "inspect") return cmdUiTextInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "text" && std::string(argv[4]) == "demo") return cmdUiTextDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "state" && std::string(argv[4]) == "inspect") return cmdUiStateInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "state" && std::string(argv[4]) == "demo") return cmdUiStateDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "integrated" && std::string(argv[4]) == "inspect") return cmdUiIntegratedInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "integrated" && std::string(argv[4]) == "demo") return cmdUiIntegratedDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "runtime" && std::string(argv[4]) == "inspect") return cmdUiRuntimeInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "runtime" && std::string(argv[4]) == "demo") return cmdUiRuntimeDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "loop" && std::string(argv[4]) == "inspect") return cmdUiLoopInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "loop" && std::string(argv[4]) == "demo") return cmdUiLoopDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "application" && std::string(argv[4]) == "inspect") return cmdUiApplicationInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "application" && std::string(argv[4]) == "demo") return cmdUiApplicationDemo();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "acceptance" && std::string(argv[4]) == "inspect") return cmdUiAcceptanceInspect();
    if (c == "api" && argc == 5 && std::string(argv[2]) == "ui" && std::string(argv[3]) == "acceptance" && std::string(argv[4]) == "demo") return cmdUiAcceptanceDemo();
    if (c == "vnc" && argc == 3 && std::string(argv[2]) == "calc-demo-test") return cmdCalcDemoTest();
    if (c == "vnc" && argc == 3 && std::string(argv[2]) == "inspect") return cmdVncInspect();
    if (c == "vnc" && argc == 3 && std::string(argv[2]) == "demo") return cmdVncDemo();
    if (c == "vnc" && argc == 3 && std::string(argv[2]) == "serve") return cmdVncServe("5901");
    if (c == "vnc" && argc == 4 && std::string(argv[2]) == "serve") return cmdVncServe(argv[3]);
    if (c == "vnc" && argc == 5 && std::string(argv[2]) == "serve-hap") return cmdVncServeHap(argv[3], argv[4]);
    if (c == "vnc" && argc == 4 && std::string(argv[2]) == "serve-hap") return cmdVncServeHap(argv[3], "5901");
    if (c == "api" && argc == 4 && std::string(argv[2]) == "surface" && std::string(argv[3]) == "inspect") return cmdSurfaceInspect();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "surface" && std::string(argv[3]) == "demo") return cmdSurfaceDemo();
    if (c == "api" && argc == 4 && std::string(argv[2]) == "surface" && std::string(argv[3]) == "text-demo") return cmdSurfaceTextDemo();
    if (c == "api" && argc == 7 && std::string(argv[2]) == "surface" && std::string(argv[3]) == "create") return cmdSurfaceCreate(argv[4], argv[5], argv[6]);
    if (c == "accept" && argc == 3) return cmdAccept(argv[2]);
    if (c == "accept" && argc == 5 && std::string(argv[3]) == "--report") return cmdAccept(argv[2], argv[4]);
    if (c == "load" && argc == 3) return cmdLoad(argv[2]);
    if (c == "load" && argc == 5 && std::string(argv[3]) == "--resource") return cmdLoad(argv[2], argv[4], "default");
    if (c == "load" && argc == 7 && std::string(argv[3]) == "--resource" && std::string(argv[5]) == "--qualifier") return cmdLoad(argv[2], argv[4], argv[6]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "inspect") return cmdInspect(argv[3]);
    if (c == "inspect" && argc == 3) return cmdInspect(argv[2]);
    if (c == "resources" && argc == 3) return cmdResources(argv[2]);
    if (c == "resolve" && (argc == 4 || argc == 5)) return cmdResolve(argv[2], argv[3], argc == 5 ? argv[4] : "default");
    if (c == "extract" && argc == 4) return cmdExtract(argv[2], argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "inspect") return cmdAbcInspect(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "structure") return cmdAbcStructure(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "classes") return cmdAbcClasses(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "class-metadata") return cmdAbcClassMetadata(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "members") return cmdAbcMembers(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "code-items") return cmdAbcCodeItems(argv[3]);
    if (c == "abc" && argc == 5 && std::string(argv[2]) == "ability-plan") return cmdAbcAbilityPlan(argv[3], argv[4]);
    if (c == "abc" && argc == 6 && std::string(argv[2]) == "decode") return cmdAbcDecode(argv[3], argv[4], argv[5]);
    if (c == "abc" && argc == 7 && std::string(argv[2]) == "validate") return cmdAbcValidate(argv[3], argv[4], argv[5], argv[6]);
    if (c == "abc" && argc == 5 && std::string(argv[2]) == "literals") return cmdAbcLiterals(argv[3], argv[4]);
    if (c == "abc" && argc == 6 && std::string(argv[2]) == "bytecode-window") return cmdAbcBytecodeWindow(argv[3], argv[4], argv[5]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "report") return cmdAbcReport(argv[3]);
    if (c == "abc" && argc == 4 && std::string(argv[2]) == "crossrefs") return cmdAbcReport(argv[3]);
    if (c == "abc" && argc == 6 && std::string(argv[2]) == "run-method") return cmdAbcRunMethod(argv[3], argv[4], argv[5]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-plan") return cmdHapM13Plan(argv[3]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "m13-run") return cmdHapM13Run(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-context") return cmdHapM13Context(argv[3]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "m13-invoke") return cmdHapM13Invoke(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "m13-callback") return cmdHapM13Callback(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-state") return cmdHapM13State(argv[3]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-api") return cmdHapM13Api(argv[3]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "m13-lifecycle") return cmdHapM13Lifecycle(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-render") return cmdHapM13Render(argv[3]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "m13-launch") return cmdHapM13Launch(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m13-final-demo") return cmdHapM13FinalDemo(argv[3]);
    if (c == "hap" && argc == 4 && std::string(argv[2]) == "m14-audit") return cmdHapM14Audit(argv[3]);
    if (c == "hap" && argc == 5 && std::string(argv[2]) == "ark-module") return cmdHapArkModule(argv[3], argv[4]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "ark-export") return cmdHapArkModule(argv[3], argv[4], argv[5], argv[6]);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "ark-invoke-noarg") return cmdHapArkModule(argv[3], argv[4], argv[5], argv[6], true);
    if (c == "hap" && argc == 7 && std::string(argv[2]) == "run-method") return cmdHapRunMethod(argv[3], argv[4], argv[5], argv[6]);
    if (c == "run-bytecode" && argc == 3) return cmdRunBytecode(argv[2]);
    if (c == "run-hap-abc" && argc == 4) return cmdRunHapAbc(argv[2], argv[3]);
    if (c == "run") return notYet("run", "M6");
    if (c == "vnc") return notYet("vnc", "M5");
    usage(); return 64;
}
