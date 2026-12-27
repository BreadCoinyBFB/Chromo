#include "chromo/hilog_api.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <algorithm>

namespace chromo {
namespace {
struct LevelInfo { const char* name; const char* label; };
const LevelInfo kLevels[] = {
    {"debug", "DEBUG"}, {"info", "INFO"}, {"warn", "WARN"},
    {"error", "ERROR"}, {"fatal", "FATAL"}
};
const char* normalizeLevel(const std::string& value) {
    for (const auto& level : kLevels) {
        if (value == level.name || value == level.label) return level.label;
    }
    return nullptr;
}
bool parseDomain(const std::string& text, uint32_t& value) {
    if (text.empty()) return false;
    errno = 0;
    char* end = nullptr;
    unsigned long parsed = std::strtoul(text.c_str(), &end, 0);
    if (errno || end == text.c_str() || !end || *end || parsed > 0xffffffffUL) return false;
    value = static_cast<uint32_t>(parsed);
    return true;
}
bool safeField(const std::string& value) {
    return !value.empty() && value.find_first_of("\r\n\t") == std::string::npos;
}
void emit(const char* level, uint32_t domain, const std::string& tag, const std::string& message) {
    std::printf("[%s] [domain=0x%08x] [%s] %s\n", level, domain, tag.c_str(), message.c_str());
}
}

int cmdHiLogInspect() {
    std::printf("HarmonyOS HiLog API Foundation (M3.5)\n");
    std::printf("Levels              : DEBUG, INFO, WARN, ERROR, FATAL\n");
    std::printf("Record fields       : level, domain, tag, message\n");
    std::printf("Output              : native stdout diagnostic formatter\n");
    std::printf("Filtering           : not implemented\n");
    std::printf("ArkTS callable      : no\n");
    std::printf("HarmonyOS service   : not integrated\n");
    return 0;
}

int cmdHiLogWrite(const std::string& levelText, const std::string& domainText,
                  const std::string& tag, const std::string& message) {
    const char* level = normalizeLevel(levelText);
    uint32_t domain = 0;
    if (!level) {
        std::fprintf(stderr, "HiLog: invalid level '%s' (use DEBUG, INFO, WARN, ERROR, FATAL)\n", levelText.c_str());
        return 64;
    }
    if (!parseDomain(domainText, domain)) {
        std::fprintf(stderr, "HiLog: invalid domain '%s' (expected an unsigned integer)\n", domainText.c_str());
        return 64;
    }
    if (!safeField(tag) || !safeField(message)) {
        std::fprintf(stderr, "HiLog: tag and message must be non-empty and single-line\n");
        return 64;
    }
    emit(level, domain, tag, message);
    return 0;
}

int cmdHiLogDemo() {
    std::printf("Chromo native HiLog demonstration (M3.5)\n");
    emit("INFO", 0xD001100, "Application", "Ability initialized");
    emit("DEBUG", 0xD001200, "ResourceManager", "Resource index attached");
    emit("WARN", 0xD001300, "ArkRuntime", "API implementation pending");
    emit("ERROR", 0xD001400, "Compatibility", "Example diagnostic only");
    std::printf("Result              : 4 native log records emitted\n");
    std::printf("Note                : native formatter only; no ArkTS execution or HarmonyOS HiLog service\n");
    return 0;
}
}
