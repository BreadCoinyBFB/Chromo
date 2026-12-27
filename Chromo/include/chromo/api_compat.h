#pragma once
#include <cstddef>
#include <string>
#include <vector>
#include <cstdint>
#include <functional>

namespace chromo {
struct ApiArchitectureProfile {
    std::string name;
    unsigned majorVersion;
    unsigned minorVersion;
    size_t maxModules;
    size_t maxMethodsPerModule;
};

struct ApiMethodDescriptor {
    std::string name;
    size_t argumentCount;
    std::string signature;
};

struct ApiModuleDescriptor {
    unsigned id;
    std::string namespaceName;
    std::string version;
    std::vector<ApiMethodDescriptor> methods;
};

struct ApiModuleMetadata {
    std::string namespaceName;
    std::string area;
    std::string purpose;
    std::string compatibilityStatus;
};

class ApiModuleCatalog {
public:
    bool registerModule(const ApiModuleMetadata& metadata);
    const ApiModuleMetadata* find(const std::string& namespaceName) const;
    const std::vector<ApiModuleMetadata>& modules() const;
private:
    std::vector<ApiModuleMetadata> modules_;
};

struct ApiApplicationContext {
    std::string bundleName;
    std::string moduleName;
    std::string deviceModel;
    std::string hostPlatform;
    std::vector<std::string> capabilities;
    std::vector<std::string> permissions;
    bool valid() const;
    bool hasCapability(const std::string& capability) const;
    bool hasPermission(const std::string& permission) const;
};

struct ApiInvocationResult {
    bool success = false;
    int64_t integerValue = 0;
    std::string diagnostic;
};

struct ApiResolution {
    bool resolved = false;
    unsigned moduleId = 0;
    std::string namespaceName;
    std::string methodName;
    size_t expectedArguments = 0;
    std::string signature;
    std::string diagnostic;
};


struct ApiServiceDescriptor {
    unsigned id = 0;
    std::string name;
    bool available = false;
    std::vector<std::string> requiredPermissions;
};

class ApiServiceRegistry {
public:
    bool registerService(const std::string& name, bool available,
                         const std::vector<std::string>& requiredPermissions = {}, unsigned* assignedId = nullptr);
    bool setAvailable(const std::string& name, bool available);
    const ApiServiceDescriptor* resolve(const std::string& name) const;
    bool authorize(const std::string& name, const ApiApplicationContext& context, std::string* diagnostic = nullptr) const;
    const std::vector<ApiServiceDescriptor>& services() const;
private:
    std::vector<ApiServiceDescriptor> services_;
};

enum class ApiAsyncState { Pending, Completed, Failed, Cancelled };
struct ApiAsyncOperation {
    unsigned id = 0;
    ApiAsyncState state = ApiAsyncState::Pending;
    std::string eventName;
    std::string payload;
};
class ApiAsyncQueue {
public:
    explicit ApiAsyncQueue(size_t capacity = 32, size_t maxPayload = 1024);
    bool enqueue(const std::string& eventName, const std::string& payload, unsigned* id = nullptr);
    bool complete(unsigned id, bool success);
    bool cancel(unsigned id);
    const ApiAsyncOperation* find(unsigned id) const;
    size_t pendingCount() const;
private:
    size_t capacity_, maxPayload_;
    unsigned nextId_ = 1;
    std::vector<ApiAsyncOperation> operations_;
};

class ApiEventBus {
public:
    bool subscribe(const std::string& eventName, std::function<void(const std::string&)> handler);
    size_t dispatch(const std::string& eventName, const std::string& payload, size_t maxPayload = 1024) const;
private:
    struct Listener { std::string eventName; std::function<void(const std::string&)> handler; };
    std::vector<Listener> listeners_;
};

class ApiCompatibilityRegistry {
public:
    explicit ApiCompatibilityRegistry(ApiArchitectureProfile profile);
    bool registerModule(const std::string& namespaceName, const std::string& version, unsigned* assignedId = nullptr);
    bool registerMethod(const std::string& namespaceName, const ApiMethodDescriptor& method);
    ApiResolution resolve(const std::string& namespaceName, const std::string& methodName,
                          size_t argumentCount, const std::string& requestedVersion) const;
    bool bindNative(const std::string& namespaceName, const std::string& methodName,
                    std::function<ApiInvocationResult(const std::vector<int64_t>&, const ApiApplicationContext&)> handler);
    ApiInvocationResult invoke(const ApiResolution& resolution, const std::vector<int64_t>& arguments,
                               const ApiApplicationContext& context) const;
    const ApiArchitectureProfile& profile() const;
    const std::vector<ApiModuleDescriptor>& modules() const;
private:
    ApiArchitectureProfile profile_;
    std::vector<ApiModuleDescriptor> modules_;
    struct NativeBinding { std::string namespaceName; std::string methodName;
        std::function<ApiInvocationResult(const std::vector<int64_t>&, const ApiApplicationContext&)> handler; };
    std::vector<NativeBinding> bindings_;
};

int cmdApiM10Inspect();
int cmdApiM10Demo();
int cmdApiM10Hap(const char* path);
}
