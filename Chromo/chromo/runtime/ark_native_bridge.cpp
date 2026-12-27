#include "chromo/ark_native_bridge.h"
#include <cstdio>
#include <utility>

#ifdef CHROMO_HAS_EMBEDDED_ARK
#include "ecmascript/napi/include/jsnapi.h"
#endif

namespace chromo {
struct ArkNativeModuleBridge::CallbackData {
    std::string operation;
    std::string value;
};

#ifdef CHROMO_HAS_EMBEDDED_ARK
namespace {
panda::Local<panda::JSValueRef> bridgeCallback(panda::JsiRuntimeCallInfo* info) {
    if (!info) return {};
    auto* data = static_cast<ArkNativeModuleBridge::CallbackData*>(info->GetData());
    panda::EcmaVM* vm = info->GetVM();
    if (!data || !vm) return {};

    if (data->operation == "hilog.info" || data->operation == "hilog.error") {
        std::fprintf(stdout, "[Chromo Ark bridge] [%s] %s\n",
                     data->operation == "hilog.error" ? "ERROR" : "INFO",
                     data->value.c_str());
        return panda::StringRef::NewFromUtf8(vm, "logged");
    }
    return panda::StringRef::NewFromUtf8(vm, data->value.c_str());
}

bool addFunction(panda::EcmaVM* vm, panda::Local<panda::ObjectRef> target,
                 const char* property, const std::string& operation,
                 const std::string& value,
                 std::vector<std::unique_ptr<ArkNativeModuleBridge::CallbackData>>& storage,
                 std::string& error) {
    auto data = std::make_unique<ArkNativeModuleBridge::CallbackData>();
    data->operation = operation;
    data->value = value;
    auto* raw = data.get();
    panda::Local<panda::FunctionRef> function =
        panda::FunctionRef::New(vm, bridgeCallback, nullptr, raw);
    if (function.IsEmpty() || !target->Set(vm, property, function)) {
        error = std::string("Ark rejected native bridge function: ") + property;
        return false;
    }
    storage.push_back(std::move(data));
    return true;
}

bool addNamespace(panda::EcmaVM* vm, panda::Local<panda::ObjectRef> root,
                  const char* name, panda::Local<panda::ObjectRef>& out,
                  std::string& error) {
    out = panda::ObjectRef::New(vm);
    if (out.IsEmpty() || !root->Set(vm, name, out)) {
        error = std::string("Ark rejected native bridge namespace: ") + name;
        return false;
    }
    return true;
}
}
#endif

ArkNativeModuleBridge::ArkNativeModuleBridge() = default;
ArkNativeModuleBridge::~ArkNativeModuleBridge() { reset(); }

bool ArkNativeModuleBridge::install(void* opaqueVm, const std::string& bundleName,
                                    const std::string& moduleName,
                                    const std::string& assetRoot,
                                    std::string& error) {
    error.clear();
#ifndef CHROMO_HAS_EMBEDDED_ARK
    (void)opaqueVm; (void)bundleName; (void)moduleName; (void)assetRoot;
    error = "embedded Ark support is disabled; native bridge cannot be installed";
    return false;
#else
    auto* vm = static_cast<panda::EcmaVM*>(opaqueVm);
    if (!vm || bundleName.empty() || moduleName.empty() || assetRoot.empty()) {
        error = "native bridge requires a live EcmaVM and complete HAP identity";
        return false;
    }

    panda::LocalScope scope(vm);
    panda::Local<panda::ObjectRef> global = panda::JSNApi::GetGlobalObject(vm);
    panda::Local<panda::ObjectRef> root = panda::ObjectRef::New(vm);
    if (global.IsEmpty() || root.IsEmpty() || !global->Set(vm, "__chromoNative", root)) {
        error = "Ark rejected the __chromoNative global bridge object";
        return false;
    }

    panda::Local<panda::ObjectRef> hilog, ability, resources, window;
    if (!addNamespace(vm, root, "hilog", hilog, error) ||
        !addNamespace(vm, root, "ability", ability, error) ||
        !addNamespace(vm, root, "resourceManager", resources, error) ||
        !addNamespace(vm, root, "window", window, error)) {
        return false;
    }

    if (!addFunction(vm, hilog, "info", "hilog.info", "ArkTS invoked Chromo native HiLog bridge",
                     callbackData_, error) ||
        !addFunction(vm, hilog, "error", "hilog.error", "ArkTS invoked Chromo native HiLog error bridge",
                     callbackData_, error) ||
        !addFunction(vm, ability, "getBundleName", "ability.getBundleName", bundleName,
                     callbackData_, error) ||
        !addFunction(vm, ability, "getModuleName", "ability.getModuleName", moduleName,
                     callbackData_, error) ||
        !addFunction(vm, resources, "getAssetRoot", "resourceManager.getAssetRoot", assetRoot,
                     callbackData_, error) ||
        !addFunction(vm, window, "getBackend", "window.getBackend", "Chromo VNC framebuffer",
                     callbackData_, error)) {
        return false;
    }

    installed_ = true;
    return true;
#endif
}

void ArkNativeModuleBridge::reset() noexcept {
    callbackData_.clear();
    installed_ = false;
}

} // namespace chromo
