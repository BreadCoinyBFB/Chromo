#pragma once
#include "chromo/ark_embed.h"
#include "chromo/hap.h"
#include <string>
#include <vector>

namespace chromo {
// M14.10 foreground HAP runtime owner. Keeps the decoded ABC and Ark VM alive
// for the lifetime of a foreground application session.
class HapArkApplicationSession {
public:
    HapArkApplicationSession() = default;
    HapArkApplicationSession(const HapArkApplicationSession&) = delete;
    HapArkApplicationSession& operator=(const HapArkApplicationSession&) = delete;
    EmbeddedArkResult start(const HapPackage& package, std::string& error);
    void shutdown() noexcept;
    bool active() const noexcept { return active_; }
    const EmbeddedArkResult& lastResult() const noexcept { return lastResult_; }
private:
    EmbeddedArkSession ark_;
    std::vector<uint8_t> abc_;
    EmbeddedArkResult lastResult_;
    bool active_ = false;
};
}
