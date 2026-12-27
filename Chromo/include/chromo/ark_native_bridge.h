#pragma once
#include <memory>
#include <string>
#include <vector>

namespace chromo {

// Installs Chromo-owned native functions on the live Ark VM global object.
// The bridge deliberately does not claim to register HarmonyOS @ohos imports.
class ArkNativeModuleBridge {
public:
    struct CallbackData;
    ArkNativeModuleBridge();
    ~ArkNativeModuleBridge();
    ArkNativeModuleBridge(const ArkNativeModuleBridge&) = delete;
    ArkNativeModuleBridge& operator=(const ArkNativeModuleBridge&) = delete;

    bool install(void* vm, const std::string& bundleName,
                 const std::string& moduleName, const std::string& assetRoot,
                 std::string& error);
    void reset() noexcept;
    bool installed() const noexcept { return installed_; }
    std::size_t functionCount() const noexcept { return callbackData_.size(); }

private:
    std::vector<std::unique_ptr<CallbackData>> callbackData_;
    bool installed_ = false;
};

} // namespace chromo
