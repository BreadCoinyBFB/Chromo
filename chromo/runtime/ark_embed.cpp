#include "chromo/ark_embed.h"
#include "chromo/ark_native_bridge.h"
#include <climits>
#include <algorithm>
#include <utility>

#ifdef CHROMO_HAS_EMBEDDED_ARK
#include "ecmascript/napi/include/jsnapi.h"
#include "chromo/ark_lifecycle_invoker.h"
#endif

namespace chromo {
struct EmbeddedArkSession::Impl {
    void* vm = nullptr;
    ArkNativeModuleBridge nativeBridge;
    ~Impl() {
        nativeBridge.reset();
#ifdef CHROMO_HAS_EMBEDDED_ARK
        if (vm) panda::JSNApi::DestroyJSVM(static_cast<panda::EcmaVM*>(vm));
#endif
        vm = nullptr;
    }
};

EmbeddedArkSession::EmbeddedArkSession() : impl_(new Impl()) {}
EmbeddedArkSession::~EmbeddedArkSession() { shutdown(); }
EmbeddedArkSession::EmbeddedArkSession(EmbeddedArkSession&&) noexcept = default;
EmbeddedArkSession& EmbeddedArkSession::operator=(EmbeddedArkSession&&) noexcept = default;

bool EmbeddedArkSession::available() const noexcept {
#ifdef CHROMO_HAS_EMBEDDED_ARK
    return true;
#else
    return false;
#endif
}

void EmbeddedArkSession::shutdown() noexcept {
    // Destroying Impl releases the VM exactly once. Reset also makes explicit
    // shutdown idempotent and leaves the moved-from/session object reusable.
    impl_.reset();
}

EmbeddedArkResult EmbeddedArkSession::execute(const std::vector<uint8_t>& abc,
                                         const std::string& logicalName,
                                         const std::string& bundleName,
                                         const std::string& moduleName,
                                         const std::string& assetRoot,
                                         const std::string& entryPoint,
                                         const std::string& exportKey,
                                         const std::string& lifecycleMethod,
                                         bool invokeNoArgLifecycle) {
    if (!impl_) impl_.reset(new Impl());
    EmbeddedArkResult result;
#ifndef CHROMO_HAS_EMBEDDED_ARK
    (void)abc;
    (void)logicalName;
    (void)bundleName;
    (void)moduleName;
    (void)assetRoot;
    (void)entryPoint;
    (void)exportKey;
    (void)lifecycleMethod;
    (void)invokeNoArgLifecycle;
    result.diagnostic = "this Chromo build has no embedded OpenHarmony Ark runtime; configure with CHROMO_BUILD_ARK=ON";
    return result;
#else
    result.available = true;
    if (abc.empty() || abc.size() > static_cast<size_t>(INT_MAX)) {
        result.diagnostic = "ABC module buffer is empty or exceeds the Ark API size limit";
        return result;
    }

    panda::EcmaVM* vm = static_cast<panda::EcmaVM*>(impl_->vm);
    if (vm == nullptr) {
        panda::RuntimeOption options;
        options.SetEnableAsmInterpreter(true);
        options.SetEnableBuiltinsLazy(true);
        options.SetGcType(panda::RuntimeOption::GC_TYPE::GEN_GC);
        vm = panda::JSNApi::CreateJSVM(options);
        if (vm == nullptr) {
            result.diagnostic = "OpenHarmony JSNApi could not initialize an EcmaVM";
            return result;
        }
        impl_->vm = vm;
    }
    result.initialized = true;

    // Ark's secure OHM-URL entry API is required for an application bundle:
    // ExecuteModuleBuffer derives its entry record from the ABC filename and
    // cannot be told which Ability module to bootstrap. The ABC filename must
    // be the extracted ets/modules.abc file (not the containing directory).
    // This sets package identity only; HarmonyOS native modules are not yet
    // registered, so unresolved framework imports must remain visible errors.
    if (bundleName.empty() || moduleName.empty() || assetRoot.empty() || entryPoint.empty()) {
        result.diagnostic = "bundle, module, ABC asset root, and Ability source entry are required";
        return result;
    }
    panda::JSNApi::SetBundle(vm, true);
    panda::JSNApi::SetBundleName(vm, bundleName);
    panda::JSNApi::SetModuleName(vm, moduleName);
    std::string bridgeError;
    if (!impl_->nativeBridge.install(vm, bundleName, moduleName, assetRoot, bridgeError)) {
        result.diagnostic = "Chromo native bridge installation failed: " + bridgeError;
        return result;
    }

    std::string recordPath = entryPoint;
    while (recordPath.rfind("./", 0) == 0) recordPath.erase(0, 2);
    if (recordPath.size() >= 3 && recordPath.compare(recordPath.size() - 3, 3, ".ts") == 0) {
        recordPath.resize(recordPath.size() - 3);
    } else if (recordPath.size() >= 4 && recordPath.compare(recordPath.size() - 4, 4, ".ets") == 0) {
        recordPath.resize(recordPath.size() - 4);
    }
    std::replace(recordPath.begin(), recordPath.end(), '\\', '/');
    if (recordPath.empty() || recordPath.front() == '/' || recordPath.find("..") != std::string::npos ||
        recordPath.find('\\') != std::string::npos || logicalName != "ets/modules.abc") {
        result.diagnostic = "unsupported or unsafe HAP module/Ability record path";
        return result;
    }
    const std::string ohmUrl = "@bundle:" + bundleName + "/" + moduleName + "/" + recordPath;
    // OpenHarmony validates this logical install path (not an arbitrary /tmp
    // path) before loading the caller-owned ABC buffer. The buffer itself is
    // read from the extracted HAP; framework resource-file mapping is a
    // separate adapter and is not claimed by this bridge.
    const std::string abcPath = "/data/storage/el1/bundle/" + moduleName + "/" + logicalName;

    // Execute the original HAP ABC buffer at the MainAbility OHM URL. This is
    // the upstream API that accepts an explicit bundle entry point.
    bool executed = panda::JSNApi::ExecuteSecureWithOhmUrl(
        vm, const_cast<uint8_t*>(abc.data()), static_cast<int32_t>(abc.size()), abcPath, ohmUrl);
    if (executed) {
        panda::JSNApi::ExecutePendingJob(vm);
        result.executed = true;
        result.diagnostic = "OpenHarmony Ark executed the requested bundle entry module";
        if (!exportKey.empty() && !lifecycleMethod.empty()) {
            // Keep all Local handles inside an explicit Ark handle scope.
            {
                panda::LocalScope localScope(vm);
                // The export key is deliberately supplied by the caller. Do not
                // assume that a source Ability name is also its ABC export key.
                panda::Local<panda::ObjectRef> exported =
                    panda::JSNApi::GetExportObjectFromOhmUrl(vm, ohmUrl, exportKey);
                if (exported.IsEmpty() || exported->IsNull()) {
                    result.diagnostic += "; requested module export was not resolved: " + exportKey;
                } else {
                    result.exportResolved = true;
                    panda::Local<panda::JSValueRef> candidate = exported->Get(vm, lifecycleMethod.c_str());
                    if (!candidate.IsEmpty() && candidate->IsFunction(vm)) {
                        result.lifecycleCallable = true;
                        result.diagnostic += "; export resolved and lifecycle property is callable: " + lifecycleMethod;
                        // These three HarmonyOS Ability callbacks have no declared
                        // framework parameters. Invoke only on explicit request;
                        // never synthesize AbilityContext or WindowStage values.
                        const bool noArgCallback = lifecycleMethod == "onDestroy" ||
                                                   lifecycleMethod == "onBackground" ||
                                                   lifecycleMethod == "onForeground";
                        if (invokeNoArgLifecycle && noArgCallback) {
                            std::vector<panda::Local<panda::JSValueRef>> noArguments;
                            panda::Local<panda::JSValueRef> receiver = exported;
                            const ArkLifecycleInvocationResult invocation =
                                invokeCallableLifecycle(vm, candidate, receiver, noArguments);
                            result.lifecycleInvocationAttempted = invocation.attempted;
                            result.lifecycleInvocationException = invocation.exceptionCaught;
                            result.lifecycleInvocationSucceeded = invocation.attempted && !invocation.exceptionCaught;
                            result.diagnostic += result.lifecycleInvocationSucceeded
                                ? "; lifecycle callback invocation returned without an Ark exception"
                                : "; lifecycle callback invocation did not complete cleanly";
                        } else if (invokeNoArgLifecycle) {
                            result.diagnostic += "; invocation refused: callback requires framework arguments or is not allowlisted as no-argument";
                        }
                    } else {
                        result.diagnostic += "; export resolved but lifecycle property is not callable: " + lifecycleMethod;
                    }
                }
            }
        }
    } else {
        // Preserve the upstream exception details while retaining the session VM.
        // PrintExceptionInfo is part of the pinned JSNApi public surface.
        panda::JSNApi::PrintExceptionInfo(vm);
        result.diagnostic = "OpenHarmony Ark rejected the requested bundle entry module; see Ark exception output above";
    }
    return result;
#endif
}

EmbeddedArkResult executeWithEmbeddedArk(const std::vector<uint8_t>& abc,
                                         const std::string& logicalName,
                                         const std::string& bundleName,
                                         const std::string& moduleName,
                                         const std::string& assetRoot,
                                         const std::string& entryPoint,
                                         const std::string& exportKey,
                                         const std::string& lifecycleMethod,
                                         bool invokeNoArgLifecycle) {
    EmbeddedArkSession session;
    return session.execute(abc, logicalName, bundleName, moduleName, assetRoot,
                           entryPoint, exportKey, lifecycleMethod, invokeNoArgLifecycle);
}

} // namespace chromo
