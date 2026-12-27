#include "chromo/resource_index.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <limits>
#include <map>
#include <set>
#include <sstream>

namespace chromo {
namespace {
bool rangeOk(size_t off, size_t len, size_t size) {
    return off <= size && len <= size - off;
}
uint16_t u16(const std::vector<uint8_t>& b, size_t p) {
    return static_cast<uint16_t>(b[p]) |
           (static_cast<uint16_t>(b[p + 1]) << 8);
}
uint32_t u32(const std::vector<uint8_t>& b, size_t p) {
    return static_cast<uint32_t>(b[p]) |
           (static_cast<uint32_t>(b[p + 1]) << 8) |
           (static_cast<uint32_t>(b[p + 2]) << 16) |
           (static_cast<uint32_t>(b[p + 3]) << 24);
}
bool tagAt(const std::vector<uint8_t>& b, size_t p, const char* tag) {
    return rangeOk(p, 4, b.size()) && b[p] == tag[0] && b[p + 1] == tag[1] &&
           b[p + 2] == tag[2] && b[p + 3] == tag[3];
}
std::string typeName(uint32_t t) {
    static const char* names[] = {"values", "animation", "drawable", "layout", "menu", "mipmap", "raw", "xml",
        "integer", "string", "string-array", "int-array", "boolean", "dimen", "color", "id", "theme",
        "plurals", "float", "media", "profile", "svg", "pattern"};
    return t < sizeof(names) / sizeof(names[0]) ? names[t] : "unknown";
}
std::string qualifierString(const std::vector<std::pair<uint32_t, uint32_t>>& params) {
    std::vector<std::string> parts;
    for (const auto& kv : params) {
        const uint32_t t = kv.first, v = kv.second;
        if (t == 0 || t == 1 || t == 5) {
            std::string s;
            for (int shift = 24; shift >= 0; shift -= 8) {
                char c = static_cast<char>((v >> shift) & 255);
                if (c) s.push_back(c);
            }
            if (!s.empty()) parts.push_back(s);
        } else if (t == 2) {
            const char* s = v == 120 ? "sdpi" : v == 160 ? "mdpi" : v == 240 ? "ldpi" :
                v == 320 ? "xldpi" : v == 480 ? "xxldpi" : v == 640 ? "xxxldpi" : nullptr;
            parts.push_back(s ? s : ("density-" + std::to_string(v)));
        } else if (t == 3) parts.push_back(v == 0 ? "vertical" : "horizontal");
        else if (t == 4) {
            const char* s = v == 0 ? "phone" : v == 1 ? "tablet" : v == 2 ? "car" :
                v == 3 ? "pad" : v == 4 ? "tv" : v == 6 ? "wearable" : nullptr;
            parts.push_back(s ? s : ("device-" + std::to_string(v)));
        } else if (t == 6) parts.push_back(v == 0 ? "dark" : "light");
        else if (t == 7) parts.push_back("mcc" + std::to_string(v));
        else if (t == 8) parts.push_back("mnc" + std::to_string(v));
        else parts.push_back("key" + std::to_string(t) + "-" + std::to_string(v));
    }
    if (parts.empty()) return "default";
    std::string out;
    for (const auto& p : parts) { if (!out.empty()) out += "-"; out += p; }
    return out;
}
struct ResourceName {
    uint32_t id = 0;
    uint32_t offset = 0;
    uint32_t type = 0;
    std::string name;
};
struct ResourceValue {
    uint32_t configId = 0;
    uint32_t dataOffset = 0;
};
struct ResourceInfo {
    uint32_t id = 0;
    std::vector<ResourceValue> values;
};
}

bool decodeResourceIndex(const std::vector<uint8_t>& b, ResourceIndexReport& r, std::string& err) {
    r = ResourceIndexReport{};
    err.clear();
    constexpr size_t VERSION_LEN = 128;
    constexpr size_t HEADER_LEN = VERSION_LEN + 12;
    constexpr uint32_t MAX_RECORDS = 100000;

    if (b.size() < HEADER_LEN) {
        err = "resources.index is shorter than the 140-byte RestoolV2 header";
        return false;
    }
    r.version.assign(reinterpret_cast<const char*>(b.data()), VERSION_LEN);
    const auto nul = r.version.find('\0');
    if (nul != std::string::npos) r.version.resize(nul);
    while (!r.version.empty() && std::isspace(static_cast<unsigned char>(r.version.back()))) r.version.pop_back();
    if (r.version.rfind("RestoolV2", 0) != 0) {
        err = "unsupported resources.index format (expected RestoolV2)";
        return false;
    }

    r.declaredLength = u32(b, VERSION_LEN);
    r.keyCount = u32(b, VERSION_LEN + 4);
    const uint32_t dataBlockOffset = u32(b, VERSION_LEN + 8);
    if (r.declaredLength < HEADER_LEN || r.declaredLength > b.size()) {
        err = "RestoolV2 declared length is outside the available data";
        return false;
    }
    if (r.keyCount > MAX_RECORDS || dataBlockOffset < HEADER_LEN || dataBlockOffset > r.declaredLength - 12) {
        err = "invalid RestoolV2 key count or data-block offset";
        return false;
    }

    const size_t limit = r.declaredLength;
    size_t cursor = HEADER_LEN;
    std::map<uint32_t, std::vector<std::pair<uint32_t, uint32_t>>> configs;
    for (uint32_t i = 0; i < r.keyCount; ++i) {
        if (!rangeOk(cursor, 12, dataBlockOffset) || !tagAt(b, cursor, "KEYS")) {
            err = "invalid or truncated KEYS configuration header";
            return false;
        }
        const uint32_t configId = u32(b, cursor + 4);
        const uint32_t paramCount = u32(b, cursor + 8);
        cursor += 12;
        if (paramCount > 64 || !rangeOk(cursor, static_cast<size_t>(paramCount) * 8, dataBlockOffset)) {
            err = "invalid or truncated KEYS parameter list";
            return false;
        }
        std::vector<std::pair<uint32_t, uint32_t>> params;
        params.reserve(paramCount);
        for (uint32_t p = 0; p < paramCount; ++p) {
            params.emplace_back(u32(b, cursor), u32(b, cursor + 4));
            cursor += 8;
        }
        if (!configs.emplace(configId, std::move(params)).second) {
            err = "duplicate KEYS configuration ID";
            return false;
        }
    }

    const size_t idSetStart = cursor;
    if (!rangeOk(cursor, 16, dataBlockOffset) || !tagAt(b, cursor, "IDSS")) {
        err = "missing or truncated IDSS resource-index header";
        return false;
    }
    const uint32_t idSetLength = u32(b, cursor + 4);
    const uint32_t typeCount = u32(b, cursor + 8);
    const uint32_t declaredIdCount = u32(b, cursor + 12);
    if (idSetLength < 16 || idSetLength > dataBlockOffset - idSetStart ||
        typeCount > 256 || declaredIdCount > MAX_RECORDS) {
        err = "invalid IDSS length or resource counts";
        return false;
    }
    const size_t idSetEnd = idSetStart + idSetLength;
    cursor += 16;
    std::vector<ResourceName> names;
    names.reserve(declaredIdCount);
    for (uint32_t t = 0; t < typeCount; ++t) {
        if (!rangeOk(cursor, 12, idSetEnd)) { err = "truncated IDSS resource-type header"; return false; }
        const uint32_t type = u32(b, cursor);
        const uint32_t typeLength = u32(b, cursor + 4);
        const uint32_t count = u32(b, cursor + 8);
        if (typeLength < 12 || typeLength > idSetEnd - cursor || count > MAX_RECORDS) {
            err = "invalid IDSS resource-type length or count";
            return false;
        }
        const size_t typeEnd = cursor + typeLength;
        cursor += 12;
        for (uint32_t n = 0; n < count; ++n) {
            if (!rangeOk(cursor, 12, typeEnd)) { err = "truncated IDSS resource-name entry"; return false; }
            ResourceName item;
            item.id = u32(b, cursor);
            item.offset = u32(b, cursor + 4);
            const uint32_t nameLength = u32(b, cursor + 8);
            item.type = type;
            cursor += 12;
            if (nameLength == 0 || !rangeOk(cursor, nameLength, typeEnd)) {
                err = "invalid or truncated IDSS resource name";
                return false;
            }
            item.name.assign(reinterpret_cast<const char*>(b.data() + cursor), nameLength);
            cursor += nameLength;
            names.push_back(std::move(item));
        }
        if (cursor != typeEnd) { err = "IDSS resource-type length does not match its entries"; return false; }
    }
    if (cursor != idSetEnd || idSetEnd != dataBlockOffset || names.size() != declaredIdCount) {
        err = "IDSS length, resource count, or DATA offset mismatch";
        return false;
    }

    if (!tagAt(b, dataBlockOffset, "DATA")) {
        err = "missing DATA block after IDSS";
        return false;
    }
    const uint32_t dataHeaderLength = u32(b, dataBlockOffset + 4);
    const uint32_t dataCount = u32(b, dataBlockOffset + 8);
    if (dataHeaderLength < 12 || dataHeaderLength > limit - dataBlockOffset ||
        dataCount > MAX_RECORDS || dataCount != declaredIdCount) {
        err = "invalid DATA header length or resource count";
        return false;
    }
    const size_t dataHeaderEnd = static_cast<size_t>(dataBlockOffset) + dataHeaderLength;
    cursor = static_cast<size_t>(dataBlockOffset) + 12;
    std::map<uint32_t, ResourceInfo> infos;
    for (uint32_t i = 0; i < dataCount; ++i) {
        if (!rangeOk(cursor, 12, dataHeaderEnd)) { err = "truncated DATA resource-info record"; return false; }
        ResourceInfo info;
        info.id = u32(b, cursor);
        const uint32_t infoLength = u32(b, cursor + 4);
        const uint32_t valueCount = u32(b, cursor + 8);
        if (infoLength < 12 || infoLength > dataHeaderEnd - cursor || valueCount > MAX_RECORDS ||
            static_cast<uint64_t>(12) + static_cast<uint64_t>(valueCount) * 8 != infoLength) {
            err = "invalid DATA resource-info length or value count";
            return false;
        }
        cursor += 12;
        for (uint32_t v = 0; v < valueCount; ++v) {
            ResourceValue value;
            value.configId = u32(b, cursor);
            value.dataOffset = u32(b, cursor + 4);
            cursor += 8;
            if (configs.find(value.configId) == configs.end()) {
                err = "DATA record references an unknown KEYS configuration";
                return false;
            }
            info.values.push_back(value);
        }
        if (!infos.emplace(info.id, std::move(info)).second) {
            err = "duplicate DATA resource ID";
            return false;
        }
    }
    if (cursor != dataHeaderEnd) { err = "DATA header length does not match its records"; return false; }

    const size_t dataPoolStart = dataHeaderEnd;
    for (const auto& name : names) {
        auto found = infos.find(name.id);
        if (found == infos.end()) { err = "IDSS resource has no matching DATA record"; return false; }
        for (const auto& value : found->second.values) {
            const size_t off = value.dataOffset;
            if (off < dataPoolStart || !rangeOk(off, 2, limit)) {
                err = "resource data offset is outside the DATA payload";
                return false;
            }
            const uint16_t valueLength = u16(b, off);
            if (!rangeOk(off + 2, valueLength, limit)) {
                err = "resource value is truncated";
                return false;
            }
            ResourceIndexEntry entry;
            entry.id = name.id;
            entry.type = name.type;
            entry.typeName = typeName(name.type);
            entry.name = name.name;
            entry.qualifier = qualifierString(configs[value.configId]);
            entry.value.assign(reinterpret_cast<const char*>(b.data() + off + 2), valueLength);
            r.entries.push_back(std::move(entry));
        }
    }
    r.entryCount = static_cast<uint32_t>(r.entries.size());
    r.qualifiers.reserve(configs.size());
    for (const auto& config : configs) r.qualifiers.push_back(qualifierString(config.second));
    return true;
}
bool resolveResource(const ResourceIndexReport& report, uint32_t id,
                     const std::string& qualifier, ResourceIndexEntry& result,
                     bool& usedDefaultFallback, std::string& err) {
    auto lower = [](std::string value) {
        for (char& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return value;
    };
    const std::string wanted = qualifier.empty() ? "default" : lower(qualifier);
    const ResourceIndexEntry* fallback = nullptr;
    for (const auto& entry : report.entries) {
        if (entry.id != id) continue;
        const std::string available = lower(entry.qualifier);
        if (available == wanted) {
            result = entry;
            usedDefaultFallback = false;
            err.clear();
            return true;
        }
        if (available == "default") fallback = &entry;
    }
    if (fallback && wanted != "default") {
        result = *fallback;
        usedDefaultFallback = true;
        err.clear();
        return true;
    }
    if (fallback && wanted == "default") {
        result = *fallback;
        usedDefaultFallback = false;
        err.clear();
        return true;
    }
    err = "resource ID not found for requested qualifier (and no default fallback exists)";
    return false;
}

}
