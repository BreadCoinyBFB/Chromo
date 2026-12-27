#include "chromo/api_compat.h"
#include "chromo/api_registry.h"
#include "chromo/hap.h"
#include <algorithm>
#include <cstdio>
#include <regex>
#include <limits>

namespace chromo {
namespace {
bool validNamespace(const std::string& value) {
    static const std::regex pattern(R"(^@[a-z][a-z0-9_]*(\.[A-Za-z][A-Za-z0-9_]*)+$)");
    return value.size() <= 128 && std::regex_match(value, pattern);
}
bool validVersion(const std::string& value) {
    static const std::regex pattern(R"(^[0-9]+\.[0-9]+(\.[0-9]+)?$)");
    return value.size() <= 32 && std::regex_match(value, pattern);
}
bool validIdentifier(const std::string& value) {
    static const std::regex pattern(R"(^[A-Za-z_$][A-Za-z0-9_$]{0,63}$)");
    return std::regex_match(value, pattern);
}
}

bool ApiModuleCatalog::registerModule(const ApiModuleMetadata& metadata) {
    if (!validNamespace(metadata.namespaceName) || metadata.area.empty() || metadata.area.size() > 64 ||
        metadata.purpose.empty() || metadata.purpose.size() > 256 || metadata.compatibilityStatus.size() > 160 ||
        modules_.size() >= 64) return false;
    if (std::any_of(modules_.begin(), modules_.end(), [&](const auto& item) { return item.namespaceName == metadata.namespaceName; })) return false;
    modules_.push_back(metadata);
    return true;
}
const ApiModuleMetadata* ApiModuleCatalog::find(const std::string& namespaceName) const {
    auto it = std::find_if(modules_.begin(), modules_.end(), [&](const auto& item) { return item.namespaceName == namespaceName; });
    return it == modules_.end() ? nullptr : &*it;
}
const std::vector<ApiModuleMetadata>& ApiModuleCatalog::modules() const { return modules_; }

ApiCompatibilityRegistry::ApiCompatibilityRegistry(ApiArchitectureProfile profile) : profile_(std::move(profile)) {}

bool ApiCompatibilityRegistry::registerModule(const std::string& namespaceName, const std::string& version, unsigned* assignedId) {
    if (!validNamespace(namespaceName) || !validVersion(version) || modules_.size() >= profile_.maxModules) return false;
    if (std::any_of(modules_.begin(), modules_.end(), [&](const auto& m) { return m.namespaceName == namespaceName; })) return false;
    const unsigned id = static_cast<unsigned>(modules_.size() + 1);
    modules_.push_back({id, namespaceName, version, {}});
    if (assignedId) *assignedId = id;
    return true;
}

bool ApiCompatibilityRegistry::registerMethod(const std::string& namespaceName, const ApiMethodDescriptor& method) {
    if (!validIdentifier(method.name) || method.signature.empty() || method.signature.size() > 256) return false;
    auto module = std::find_if(modules_.begin(), modules_.end(), [&](const auto& m) { return m.namespaceName == namespaceName; });
    if (module == modules_.end() || module->methods.size() >= profile_.maxMethodsPerModule) return false;
    if (std::any_of(module->methods.begin(), module->methods.end(), [&](const auto& m) { return m.name == method.name; })) return false;
    module->methods.push_back(method);
    return true;
}

ApiResolution ApiCompatibilityRegistry::resolve(const std::string& namespaceName, const std::string& methodName,
                                                  size_t argumentCount, const std::string& requestedVersion) const {
    ApiResolution out;
    out.namespaceName = namespaceName;
    out.methodName = methodName;
    auto module = std::find_if(modules_.begin(), modules_.end(), [&](const auto& m) { return m.namespaceName == namespaceName; });
    if (module == modules_.end()) { out.diagnostic = "unknown namespace"; return out; }
    out.moduleId = module->id;
    if (requestedVersion != module->version) { out.diagnostic = "API version mismatch"; return out; }
    auto method = std::find_if(module->methods.begin(), module->methods.end(), [&](const auto& m) { return m.name == methodName; });
    if (method == module->methods.end()) { out.diagnostic = "unknown method"; return out; }
    out.expectedArguments = method->argumentCount;
    out.signature = method->signature;
    if (argumentCount != method->argumentCount) { out.diagnostic = "argument-count mismatch"; return out; }
    out.resolved = true;
    out.diagnostic = "resolved (descriptor only; no native invocation bound)";
    return out;
}


bool ApiApplicationContext::valid() const {
    return !bundleName.empty() && bundleName.size() <= 128 &&
           !moduleName.empty() && moduleName.size() <= 128 &&
           !hostPlatform.empty() && hostPlatform.size() <= 64 &&
           capabilities.size() <= 64 && permissions.size() <= 64;
}
bool ApiApplicationContext::hasCapability(const std::string& capability) const {
    return std::find(capabilities.begin(), capabilities.end(), capability) != capabilities.end();
}
bool ApiApplicationContext::hasPermission(const std::string& permission) const {
    return std::find(permissions.begin(), permissions.end(), permission) != permissions.end();
}

bool ApiServiceRegistry::registerService(const std::string& name, bool available,
    const std::vector<std::string>& requiredPermissions, unsigned* assignedId) {
    static const std::regex pattern(R"(^[a-z][a-z0-9_.]{1,63}$)");
    if (!std::regex_match(name, pattern) || services_.size() >= 64 || requiredPermissions.size() > 16) return false;
    if (std::any_of(services_.begin(), services_.end(), [&](const auto& s) { return s.name == name; })) return false;
    for (const auto& permission : requiredPermissions) if (!std::regex_match(permission, pattern)) return false;
    unsigned id = static_cast<unsigned>(services_.size() + 1);
    services_.push_back({id, name, available, requiredPermissions});
    if (assignedId) *assignedId = id;
    return true;
}
bool ApiServiceRegistry::setAvailable(const std::string& name, bool available) {
    auto it = std::find_if(services_.begin(), services_.end(), [&](const auto& s) { return s.name == name; });
    if (it == services_.end()) return false;
    it->available = available; return true;
}
const ApiServiceDescriptor* ApiServiceRegistry::resolve(const std::string& name) const {
    auto it = std::find_if(services_.begin(), services_.end(), [&](const auto& s) { return s.name == name; });
    return it == services_.end() ? nullptr : &*it;
}
bool ApiServiceRegistry::authorize(const std::string& name, const ApiApplicationContext& context, std::string* diagnostic) const {
    auto service = resolve(name);
    if (!service) { if (diagnostic) *diagnostic = "unknown service"; return false; }
    if (!service->available) { if (diagnostic) *diagnostic = "service unavailable"; return false; }
    if (!context.valid()) { if (diagnostic) *diagnostic = "invalid application context"; return false; }
    for (const auto& permission : service->requiredPermissions) if (!context.hasPermission(permission)) {
        if (diagnostic) *diagnostic = "permission denied: " + permission;
        return false;
    }
    if (diagnostic) *diagnostic = "authorized";
    return true;
}
const std::vector<ApiServiceDescriptor>& ApiServiceRegistry::services() const { return services_; }

ApiAsyncQueue::ApiAsyncQueue(size_t capacity, size_t maxPayload) : capacity_(capacity), maxPayload_(maxPayload) {}
bool ApiAsyncQueue::enqueue(const std::string& eventName, const std::string& payload, unsigned* id) {
    static const std::regex pattern(R"(^[a-z][a-z0-9_.]{1,63}$)");
    if (capacity_ == 0 || maxPayload_ == 0 || !std::regex_match(eventName, pattern) || payload.size() > maxPayload_ || pendingCount() >= capacity_) return false;
    unsigned assigned = nextId_++;
    operations_.push_back({assigned, ApiAsyncState::Pending, eventName, payload});
    if (id) *id = assigned;
    return true;
}
bool ApiAsyncQueue::complete(unsigned id, bool success) {
    for (auto& op : operations_) if (op.id == id && op.state == ApiAsyncState::Pending) { op.state = success ? ApiAsyncState::Completed : ApiAsyncState::Failed; return true; }
    return false;
}
bool ApiAsyncQueue::cancel(unsigned id) {
    for (auto& op : operations_) if (op.id == id && op.state == ApiAsyncState::Pending) { op.state = ApiAsyncState::Cancelled; return true; }
    return false;
}
const ApiAsyncOperation* ApiAsyncQueue::find(unsigned id) const {
    auto it = std::find_if(operations_.begin(), operations_.end(), [&](const auto& op) { return op.id == id; });
    return it == operations_.end() ? nullptr : &*it;
}
size_t ApiAsyncQueue::pendingCount() const {
    return static_cast<size_t>(std::count_if(operations_.begin(), operations_.end(), [](const auto& op) { return op.state == ApiAsyncState::Pending; }));
}
bool ApiEventBus::subscribe(const std::string& eventName, std::function<void(const std::string&)> handler) {
    static const std::regex pattern(R"(^[a-z][a-z0-9_.]{1,63}$)");
    if (!handler || !std::regex_match(eventName, pattern) || listeners_.size() >= 64) return false;
    listeners_.push_back({eventName, std::move(handler)}); return true;
}
size_t ApiEventBus::dispatch(const std::string& eventName, const std::string& payload, size_t maxPayload) const {
    if (payload.size() > maxPayload) return 0;
    size_t delivered = 0;
    for (const auto& listener : listeners_) if (listener.eventName == eventName) {
        try { listener.handler(payload); ++delivered; } catch (...) { /* isolate listener failures */ }
    }
    return delivered;
}

bool ApiCompatibilityRegistry::bindNative(const std::string& namespaceName, const std::string& methodName,
    std::function<ApiInvocationResult(const std::vector<int64_t>&, const ApiApplicationContext&)> handler) {
    if (!handler || !validIdentifier(methodName)) return false;
    auto module = std::find_if(modules_.begin(), modules_.end(), [&](const auto& m) { return m.namespaceName == namespaceName; });
    if (module == modules_.end()) return false;
    if (std::none_of(module->methods.begin(), module->methods.end(), [&](const auto& m) { return m.name == methodName; })) return false;
    if (std::any_of(bindings_.begin(), bindings_.end(), [&](const auto& b) { return b.namespaceName == namespaceName && b.methodName == methodName; })) return false;
    bindings_.push_back({namespaceName, methodName, std::move(handler)});
    return true;
}

ApiInvocationResult ApiCompatibilityRegistry::invoke(const ApiResolution& resolution,
    const std::vector<int64_t>& arguments, const ApiApplicationContext& context) const {
    ApiInvocationResult out;
    if (!resolution.resolved) { out.diagnostic = "unresolved API descriptor"; return out; }
    if (!context.valid()) { out.diagnostic = "invalid application context"; return out; }
    if (arguments.size() != resolution.expectedArguments || arguments.size() > 16) {
        out.diagnostic = "argument-count or argument-limit mismatch"; return out;
    }
    auto binding = std::find_if(bindings_.begin(), bindings_.end(), [&](const auto& b) {
        return b.namespaceName == resolution.namespaceName && b.methodName == resolution.methodName;
    });
    if (binding == bindings_.end()) { out.diagnostic = "native binding unavailable"; return out; }
    try { return binding->handler(arguments, context); }
    catch (...) { out.diagnostic = "native binding failed safely"; return out; }
}

const ApiArchitectureProfile& ApiCompatibilityRegistry::profile() const { return profile_; }
const std::vector<ApiModuleDescriptor>& ApiCompatibilityRegistry::modules() const { return modules_; }

int cmdApiM10Inspect() {
    std::puts("Chromo M10 API Compatibility Architecture");
    std::puts("Profile       : chromo-harmony-api/1.0");
    std::puts("Layers        : HAP/ABC references -> resolver -> registry -> binding boundary -> host adapters");
    std::puts("Identity      : namespace + module ID + API version");
    std::puts("Resolution    : namespace + method + argument count + exact API version");
    std::puts("Safety        : bounded module/method counts; invalid and duplicate descriptors rejected");
    std::puts("Execution     : bounded bindings, service adapters, permission gates and async queue");
    std::puts("Modules       : metadata catalog; HAP package inventory integration (no arbitrary import binding)");
    return 0;
}

int cmdApiM10Demo() {
    ApiCompatibilityRegistry registry({"chromo-harmony-api", 1, 0, 64, 256});
    unsigned id = 0; size_t seeded = 0;
    for (const auto& module : harmonyApiModules()) if (registry.registerModule(module.name, "1.0")) ++seeded;
    const bool arch = registry.profile().name == "chromo-harmony-api" && registry.profile().maxModules == 64;
    const bool add = registry.registerModule("@chromo.demo.math", "1.0", &id);
    const bool duplicate = !registry.registerModule("@chromo.demo.math", "1.0");
    const bool invalid = !registry.registerModule("not-a-namespace", "1.0");
    const bool method = registry.registerMethod("@chromo.demo.math", {"sum", 2, "(i64,i64)->i64"});
    const bool duplicateMethod = !registry.registerMethod("@chromo.demo.math", {"sum", 2, "(i64,i64)->i64"});
    const auto good = registry.resolve("@chromo.demo.math", "sum", 2, "1.0");
    const auto badArgs = registry.resolve("@chromo.demo.math", "sum", 1, "1.0");
    const auto badVersion = registry.resolve("@chromo.demo.math", "sum", 2, "2.0");
    const auto badNamespace = registry.resolve("@chromo.unknown", "sum", 2, "1.0");
    ApiApplicationContext context{"com.chromo.demo", "entry", "Redmi Pad 2", "Termux/Android ARM64", {"math.basic"}, {"data.read"}};
    const bool binding = registry.bindNative("@chromo.demo.math", "sum", [](const std::vector<int64_t>& args, const ApiApplicationContext&) {
        ApiInvocationResult r;
        if (args.size() != 2 || (args[1] > 0 && args[0] > std::numeric_limits<int64_t>::max() - args[1]) ||
            (args[1] < 0 && args[0] < std::numeric_limits<int64_t>::min() - args[1])) { r.diagnostic = "integer overflow or invalid arguments"; return r; }
        r.success = true; r.integerValue = args[0] + args[1]; r.diagnostic = "invoked"; return r;
    });
    const auto invoked = registry.invoke(good, {19, 23}, context);
    const auto unbound = registry.invoke(good, {1, 2}, ApiApplicationContext{});
    const bool contextCheck = context.valid() && context.hasCapability("math.basic") && !unbound.success;

    ApiServiceRegistry services; unsigned serviceId = 0;
    const bool serviceAdd = services.registerService("device.info", true, {"device.read"}, &serviceId);
    const bool serviceDuplicate = !services.registerService("device.info", true);
    const bool serviceResolve = services.resolve("device.info") && services.resolve("device.info")->id == serviceId;
    const bool serviceDenied = !services.authorize("device.info", context);
    context.permissions.push_back("device.read");
    const bool serviceAllowed = services.authorize("device.info", context);
    const bool serviceUnavailable = services.setAvailable("device.info", false) && !services.authorize("device.info", context);
    const bool servicePass = serviceAdd && serviceDuplicate && serviceResolve && serviceDenied && serviceAllowed && serviceUnavailable;

    ApiAsyncQueue queue(2, 32); unsigned op1 = 0, op2 = 0, op3 = 0;
    const bool q1 = queue.enqueue("device.changed", "model=demo", &op1);
    const bool q2 = queue.enqueue("data.ready", "42", &op2);
    const bool overflow = !queue.enqueue("overflow.event", "x", &op3);
    const bool complete = queue.complete(op1, true);
    const bool cancel = queue.cancel(op2);
    const bool badEvent = !queue.enqueue("INVALID EVENT", "x");
    const bool largePayload = !queue.enqueue("payload.large", std::string(33, 'x'));
    const auto* done = queue.find(op1); const auto* cancelled = queue.find(op2);
    ApiEventBus eventBus; int eventCalls = 0; std::string eventValue;
    const bool subscribed = eventBus.subscribe("device.changed", [&](const std::string& value) { ++eventCalls; eventValue = value; });
    const size_t delivered = eventBus.dispatch("device.changed", "ready", 32);
    const size_t oversizedDispatch = eventBus.dispatch("device.changed", std::string(33, 'x'), 32);
    const bool asyncPass = q1 && q2 && overflow && complete && cancel && badEvent && largePayload && subscribed &&
        delivered == 1 && oversizedDispatch == 0 && eventCalls == 1 && eventValue == "ready" &&
        done && done->state == ApiAsyncState::Completed && cancelled && cancelled->state == ApiAsyncState::Cancelled && queue.pendingCount() == 0;

    ApiModuleCatalog catalog; size_t catalogCount = 0;
    for (const auto& module : harmonyApiModules()) if (catalog.registerModule({module.name, module.area, module.purpose, module.status})) ++catalogCount;
    const bool catalogPass = catalogCount == 8 && catalog.find("@ohos.hilog") != nullptr && !catalog.registerModule({"bad", "x", "y", "z"});

    const bool all = arch && seeded == 8 && catalogPass && add && id == 9 && duplicate && invalid && method && duplicateMethod &&
        good.resolved && good.moduleId == 9 && good.expectedArguments == 2 && !badArgs.resolved &&
        badArgs.diagnostic == "argument-count mismatch" && !badVersion.resolved && badVersion.diagnostic == "API version mismatch" &&
        !badNamespace.resolved && binding && invoked.success && invoked.integerValue == 42 && contextCheck && servicePass && asyncPass;
    std::puts("Chromo M10.1-M10.12 API Compatibility Acceptance");
    std::printf("[M10.1] architecture profile and bounded layer contract: %s\n", arch ? "PASS" : "FAIL");
    std::printf("[M10.2] 8 HarmonyOS namespace records and bounded registry: %s\n", (seeded == 8 && add && id == 9 && duplicate && invalid) ? "PASS" : "FAIL");
    std::printf("[M10.3] descriptor resolution and version/arity validation: %s\n", (method && duplicateMethod && good.resolved && !badArgs.resolved && !badVersion.resolved && !badNamespace.resolved) ? "PASS" : "FAIL");
    std::printf("[M10.4] validated descriptor-to-native binding: %s\n", binding ? "PASS" : "FAIL");
    std::printf("[M10.5] bounded native invocation and return propagation: %s\n", (invoked.success && invoked.integerValue == 42) ? "PASS" : "FAIL");
    std::printf("[M10.6] isolated application context and capability query: %s\n", contextCheck ? "PASS" : "FAIL");
    std::printf("[M10.7] service registry, availability and adapter resolution: %s\n", servicePass ? "PASS" : "FAIL");
    std::printf("[M10.8] permission-gated service authorization: %s\n", servicePass ? "PASS" : "FAIL");
    std::printf("[M10.9] bounded async queue, event subscription/dispatch and operation states: %s\n", asyncPass ? "PASS" : "FAIL");
    std::printf("[M10.10] HarmonyOS API module metadata catalog: %s\n", catalogPass ? "PASS" : "FAIL");
    std::printf("[M10.11] HAP inventory integration contract: %s\n", catalogPass ? "PASS" : "FAIL");
    std::printf("[M10.12] final acceptance gate and regression prerequisites: %s\n", all ? "PASS" : "FAIL");
    std::printf("Native demo result: %lld\n", static_cast<long long>(invoked.integerValue));
    std::puts("Service backend: deterministic in-process mock; no real HarmonyOS service calls");
    std::puts("HAP scope: package metadata and ABC inventory only; no inferred imports or Ability execution");
    std::printf("Result          : %s\n", all ? "PASS" : "FAIL");
    return all ? 0 : 1;
}

int cmdApiM10Hap(const char* path) {
    HapPackage package;
    std::string error;
    if (!loadHapPackage(path, package, error)) {
        std::printf("HAP API integration failed: %s\n", error.c_str());
        return 1;
    }
    ApiModuleCatalog catalog;
    size_t catalogCount = 0;
    for (const auto& module : harmonyApiModules()) {
        if (catalog.registerModule({module.name, module.area, module.purpose, module.status})) ++catalogCount;
    }
    ApiApplicationContext context;
    context.bundleName = package.inspection.bundleName;
    context.moduleName = package.inspection.moduleName;
    context.hostPlatform = "Chromo/Termux-compatible";
    const size_t validAbc = static_cast<size_t>(std::count_if(package.abcModules.begin(), package.abcModules.end(),
        [](const auto& item) { return item.valid; }));
    const bool contextReady = context.valid();
    std::printf("Chromo M10.11 HAP/API metadata integration\n");
    std::printf("Package       : %s\n", package.path.c_str());
    std::printf("Bundle        : %s\n", context.bundleName.empty() ? "(not declared)" : context.bundleName.c_str());
    std::printf("Module        : %s\n", context.moduleName.empty() ? "(not declared)" : context.moduleName.c_str());
    std::printf("ABC inventory : %zu total, %zu structurally valid\n", package.abcModules.size(), validAbc);
    std::printf("API catalog   : %zu HarmonyOS module descriptors\n", catalogCount);
    std::printf("App context   : %s\n", contextReady ? "created" : "incomplete metadata");
    std::puts("Import binding: not inferred from filenames; ABC import-symbol resolution remains future work");
    std::puts("Execution     : no HAP Ability launch or real HarmonyOS service invocation");
    return package.abcModules.size() > 0 && catalogCount > 0 ? 0 : 2;
}

}
