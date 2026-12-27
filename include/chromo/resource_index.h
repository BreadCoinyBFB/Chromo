#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace chromo {
struct ResourceIndexEntry {
    uint32_t id = 0;
    uint32_t type = 0;
    std::string typeName;
    std::string name;
    std::string value;
    std::vector<std::string> values;
    std::string qualifier;
};
struct ResourceIndexReport {
    std::string version;
    uint32_t declaredLength = 0;
    uint32_t keyCount = 0;
    uint32_t entryCount = 0;
    std::vector<std::string> qualifiers;
    std::vector<ResourceIndexEntry> entries;
};
bool decodeResourceIndex(const std::vector<uint8_t>& bytes,
                         ResourceIndexReport& report, std::string& err);
// Select an exact qualifier when available; otherwise fall back to [default].
bool resolveResource(const ResourceIndexReport& report, uint32_t id,
                     const std::string& qualifier, ResourceIndexEntry& result,
                     bool& usedDefaultFallback, std::string& err);
}
