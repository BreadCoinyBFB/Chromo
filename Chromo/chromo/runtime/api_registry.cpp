#include "chromo/api_registry.h"
#include <cstdio>
#include <fstream>
#include <regex>
#include <set>

namespace chromo {
const std::vector<ApiModuleInfo>& harmonyApiModules() {
    // M3.1 registers module identities and compatibility metadata only.
    // Registration must never be interpreted as an implemented HarmonyOS API.
    static const std::vector<ApiModuleInfo> modules = {
        {"@ohos.app.ability", "Application", "Ability lifecycle and application ability interfaces", "native lifecycle foundation implemented; ArkTS binding pending"},
        {"@ohos.resourceManager", "Resources", "Application resource lookup and resource handles", "native resource-index lookup foundation implemented; ArkTS binding pending"},
        {"@ohos.hilog", "Diagnostics", "HarmonyOS logging interfaces", "native logging foundation implemented; ArkTS binding pending"},
        {"@ohos.window", "Windowing", "Window creation, properties, and lifecycle interfaces", "native window metadata/state foundation implemented; ArkTS binding pending"},
        {"@ohos.router", "Navigation", "Page and navigation routing interfaces", "registered; implementation pending"},
        {"@ohos.promptAction", "User interaction", "Prompt, toast, and action-sheet interfaces", "registered; implementation pending"},
        {"@ohos.file.fs", "Filesystem", "File and directory access interfaces", "registered; implementation pending"},
        {"@ohos.data.preferences", "Data", "Key-value preferences interfaces", "registered; implementation pending"}
    };
    return modules;
}

const ApiModuleInfo* findHarmonyApiModule(const std::string& name) {
    for (const auto& module : harmonyApiModules())
        if (module.name == name) return &module;
    return nullptr;
}

int cmdApiList() {
    const auto& modules = harmonyApiModules();
    std::printf("Chromo HarmonyOS API Registry (M3.1)\n");
    std::printf("Registered modules: %zu\n", modules.size());
    for (const auto& module : modules)
        std::printf("  %-28s | %-18s | %s\n", module.name.c_str(), module.area.c_str(), module.status.c_str());
    std::printf("\nRegistry metadata only; per-module implementation status is listed above.\n");
    return 0;
}

int cmdApiInspect(const std::string& name) {
    const ApiModuleInfo* module = findHarmonyApiModule(name);
    if (!module) {
        std::fprintf(stderr, "Unknown HarmonyOS API module: %s\n", name.c_str());
        std::fprintf(stderr, "Use 'chromo api list' to see registered modules.\n");
        return 4;
    }
    std::printf("HarmonyOS API module (M3.1)\n");
    std::printf("Name        : %s\n", module->name.c_str());
    std::printf("Area        : %s\n", module->area.c_str());
    std::printf("Purpose     : %s\n", module->purpose.c_str());
    std::printf("Status      : %s\n", module->status.c_str());
    std::printf("Callable    : no\n");
    return 0;
}

int cmdApiResolve(const std::string& specifier) {
    std::printf("HarmonyOS API import resolution (M3.2)\n");
    std::printf("Specifier : %s\n", specifier.c_str());
    const ApiModuleInfo* module = findHarmonyApiModule(specifier);
    if (!module) {
        std::printf("Namespace : unknown\n");
        std::printf("Resolution: unresolved (not present in M3.1 registry)\n");
        std::printf("Callable  : no\n");
        return 4;
    }
    std::printf("Namespace : HarmonyOS API\n");
    std::printf("Area      : %s\n", module->area.c_str());
    std::printf("Resolution: registered\n");
    std::printf("API status: %s\n", module->status.c_str());
    std::printf("Callable  : no\n");
    return 0;
}

int cmdApiScan(const std::string& sourcePath) {
    std::ifstream input(sourcePath);
    if (!input) {
        std::fprintf(stderr, "Cannot open source file: %s\n", sourcePath.c_str());
        return 2;
    }
    const std::regex importPattern(R"((?:\bfrom\s*|\bimport\s*\(\s*)['\"]([^'\"]+)['\"])" );
    std::set<std::string> specifiers;
    std::string line;
    while (std::getline(input, line)) {
        for (std::sregex_iterator it(line.begin(), line.end(), importPattern), end; it != end; ++it)
            specifiers.insert((*it)[1].str());
    }
    std::printf("HarmonyOS API import scan (M3.2)\n");
    std::printf("Source    : %s\n", sourcePath.c_str());
    std::printf("Imports   : %zu unique specifier(s)\n", specifiers.size());
    size_t registered = 0, unknown = 0;
    for (const auto& specifier : specifiers) {
        const ApiModuleInfo* module = findHarmonyApiModule(specifier);
        if (module) {
            ++registered;
            std::printf("  [REGISTERED; NOT CALLABLE] %s\n", specifier.c_str());
        } else {
            ++unknown;
            std::printf("  [UNKNOWN] %s\n", specifier.c_str());
        }
    }
    std::printf("Summary   : registered=%zu unknown=%zu\n", registered, unknown);
    std::printf("Note      : static source scan only; no ArkTS parsing or module execution\n");
    return unknown ? 1 : 0;
}


int cmdApiCompatibility() {
    const auto& modules = harmonyApiModules();
    size_t implemented = 0, pending = 0;
    bool unique = true, namesValid = true;
    std::set<std::string> names;
    for (const auto& module : modules) {
        if (!names.insert(module.name).second) unique = false;
        if (module.name.rfind("@ohos.", 0) != 0 || module.area.empty() || module.purpose.empty() || module.status.empty())
            namesValid = false;
        if (module.status.find("foundation implemented") != std::string::npos) ++implemented;
        else if (module.status == "registered; implementation pending") ++pending;
        else namesValid = false;
    }

    const bool expectedCount = modules.size() == 8;
    const bool expectedImplemented = implemented == 4;
    const bool expectedPending = pending == 4;
    const bool expectedKnown = findHarmonyApiModule("@ohos.app.ability") &&
        findHarmonyApiModule("@ohos.resourceManager") && findHarmonyApiModule("@ohos.hilog") &&
        findHarmonyApiModule("@ohos.window") && findHarmonyApiModule("@ohos.router") &&
        findHarmonyApiModule("@ohos.promptAction") && findHarmonyApiModule("@ohos.file.fs") &&
        findHarmonyApiModule("@ohos.data.preferences");
    const bool unknownRejected = findHarmonyApiModule("@ohos.chromo.notRegistered") == nullptr;
    const bool passed = expectedCount && unique && namesValid && expectedImplemented &&
        expectedPending && expectedKnown && unknownRejected;

    std::printf("Chromo HarmonyOS API Compatibility Check (M3.7)\n");
    std::printf("Registry modules       : %zu (expected 8) %s\n", modules.size(), expectedCount ? "[PASS]" : "[FAIL]");
    std::printf("Unique module names    : %s\n", unique ? "[PASS]" : "[FAIL]");
    std::printf("Namespace metadata    : %s\n", namesValid ? "[PASS]" : "[FAIL]");
    std::printf("Native API foundations: %zu (expected 4) %s\n", implemented, expectedImplemented ? "[PASS]" : "[FAIL]");
    std::printf("Registered-only modules: %zu (expected 4) %s\n", pending, expectedPending ? "[PASS]" : "[FAIL]");
    std::printf("Known namespace lookup: %s\n", expectedKnown ? "[PASS]" : "[FAIL]");
    std::printf("Unknown namespace reject: %s\n", unknownRejected ? "[PASS]" : "[FAIL]");
    std::printf("ArkTS callable modules : 0 (binding not implemented)\n");
    std::printf("OS service integration : not implemented\n");
    std::printf("Display/VNC integration: not implemented\n");
    std::printf("Result                 : %s\n", passed ? "M3 API compatibility checks passed" : "M3 API compatibility checks failed");
    std::printf("Scope                  : registry and native foundation metadata; not full HarmonyOS API conformance\n");
    return passed ? 0 : 1;
}

}
