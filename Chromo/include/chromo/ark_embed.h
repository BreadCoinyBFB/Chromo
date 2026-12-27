#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <memory>

namespace chromo {
struct EmbeddedArkResult {
    bool available = false;
    bool initialized = false;
    bool executed = false;
    bool exportResolved = false;
    bool lifecycleCallable = false;
    bool lifecycleInvocationAttempted = false;
    bool lifecycleInvocationSucceeded = false;
    bool lifecycleInvocationException = false;
    std::string diagnostic;
};


// Owns an Ark VM across multiple module/lifecycle operations. The owner must
// keep this object alive for the lifetime of the foreground application.
class EmbeddedArkSession {
public:
    EmbeddedArkSession();
    ~EmbeddedArkSession();
    EmbeddedArkSession(EmbeddedArkSession&&) noexcept;
    EmbeddedArkSession& operator=(EmbeddedArkSession&&) noexcept;
    EmbeddedArkSession(const EmbeddedArkSession&) = delete;
    EmbeddedArkSession& operator=(const EmbeddedArkSession&) = delete;

    EmbeddedArkResult execute(const std::vector<uint8_t>& abc,
                              const std::string& logicalName,
                              const std::string& bundleName,
                              const std::string& moduleName,
                              const std::string& assetRoot,
                              const std::string& entryPoint,
                              const std::string& exportKey = "",
                              const std::string& lifecycleMethod = "",
                              bool invokeNoArgLifecycle = false);
    bool available() const noexcept;
    void shutdown() noexcept;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// One-shot compatibility wrapper. Persistent app hosts should own EmbeddedArkSession.
// This is a real Ark runtime call, not Chromo's partial opcode VM. It does not
// install HarmonyOS native modules or perform Ability/ArkUI application launch.
EmbeddedArkResult executeWithEmbeddedArk(const std::vector<uint8_t>& abc,
                                         const std::string& logicalName,
                                         const std::string& bundleName,
                                         const std::string& moduleName,
                                         const std::string& assetRoot,
                                         const std::string& entryPoint,
                                         const std::string& exportKey = "",
                                         const std::string& lifecycleMethod = "",
                                         bool invokeNoArgLifecycle = false);
}
