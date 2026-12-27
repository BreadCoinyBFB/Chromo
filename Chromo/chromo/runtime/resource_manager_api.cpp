#include "chromo/resource_manager_api.h"
#include "chromo/hap.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace chromo {
namespace {
bool parseId(const std::string& text, uint32_t& id) {
    if (text.empty()) return false;
    errno = 0;
    char* end = nullptr;
    unsigned long value = std::strtoul(text.c_str(), &end, 0);
    if (errno || end == text.c_str() || !end || *end != '\0' || value > 0xffffffffUL) return false;
    id = static_cast<uint32_t>(value);
    return true;
}
}

int cmdResourceManagerInspect(const std::string& hapPath) {
    HapResourceReport report;
    std::string err;
    if (!inspectHapResources(hapPath, report, err)) {
        std::fprintf(stderr, "ResourceManager: cannot inspect HAP: %s\n", err.c_str());
        return 1;
    }
    if (!report.hasResourceIndex || !report.resourceIndexDecoded) {
        std::fprintf(stderr, "ResourceManager: resources.index unavailable or invalid%s%s\n",
                     report.resourceIndexError.empty() ? "" : ": ", report.resourceIndexError.c_str());
        return 3;
    }
    std::printf("HarmonyOS ResourceManager API Foundation (M3.4)\n");
    std::printf("Package             : %s\n", hapPath.c_str());
    std::printf("Resource index      : decoded (%s)\n", report.index.version.c_str());
    std::printf("Indexed entries     : %u\n", report.index.entryCount);
    std::printf("Available qualifiers:");
    if (report.index.qualifiers.empty()) std::printf(" (default only)");
    for (const auto& q : report.index.qualifiers) std::printf(" %s", q.c_str());
    std::printf("\nNative operations  : resolve metadata, get typed index value\n");
    std::printf("ArkTS callable      : no\n");
    std::printf("Binary asset reads  : not implemented\n");
    std::printf("System integration  : not implemented\n");
    return 0;
}

int cmdResourceManagerGet(const std::string& hapPath, const std::string& idText,
                          const std::string& qualifier) {
    uint32_t id = 0;
    if (!parseId(idText, id)) {
        std::fprintf(stderr, "ResourceManager: invalid resource ID '%s'\n", idText.c_str());
        return 64;
    }
    HapResourceReport report;
    std::string err;
    if (!inspectHapResources(hapPath, report, err)) {
        std::fprintf(stderr, "ResourceManager: cannot inspect HAP: %s\n", err.c_str());
        return 1;
    }
    if (!report.hasResourceIndex || !report.resourceIndexDecoded) {
        std::fprintf(stderr, "ResourceManager: resources.index unavailable or invalid%s%s\n",
                     report.resourceIndexError.empty() ? "" : ": ", report.resourceIndexError.c_str());
        return 3;
    }
    ResourceIndexEntry entry;
    bool fallback = false;
    if (!resolveResource(report.index, id, qualifier, entry, fallback, err)) {
        std::fprintf(stderr, "ResourceManager: %s\n", err.c_str());
        return 4;
    }
    std::printf("Chromo ResourceManager lookup (M3.4)\n");
    std::printf("Resource ID : 0x%08x\n", entry.id);
    std::printf("Name        : %s\n", entry.name.c_str());
    std::printf("Type        : %s\n", entry.typeName.c_str());
    std::printf("Requested   : %s\n", qualifier.c_str());
    std::printf("Selected    : %s%s\n", entry.qualifier.c_str(), fallback ? " (default fallback)" : "");
    std::printf("Value       : %s\n", entry.value.c_str());
    std::printf("Result      : metadata lookup passed\n");
    std::printf("Note        : index metadata only; no external asset decoding or ArkTS call\n");
    return 0;
}
}
