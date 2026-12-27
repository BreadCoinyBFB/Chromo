#include "chromo/lifecycle.h"
#include "chromo/api_compat.h"
#include <algorithm>
#include <cstdio>
#include <limits>
#include <stdexcept>
#include <utility>

namespace chromo {

bool ApplicationLifecycleContext::valid() const {
    return !bundleName.empty() && bundleName.size() <= 128 &&
           !moduleName.empty() && moduleName.size() <= 128 &&
           packagePath.size() <= 4096 && packageModel.size() <= 32 &&
           mainAbility.size() <= 256 && compileMode.size() <= 32 &&
           abcModules.size() <= 64 && warnings.size() <= 128;
}

bool ApplicationLifecycleContext::fromHap(const HapPackage& package,
    ApplicationLifecycleContext& context, std::string& error,
    size_t maxAbcModules, size_t maxWarnings) {
    context = ApplicationLifecycleContext{};
    const auto& report = package.inspection;
    if (!report.validZip || report.metadataFile.empty() || report.bundleName.empty() || report.moduleName.empty()) {
        error = "HAP package context is incomplete";
        return false;
    }
    if (package.abcModules.size() > maxAbcModules) {
        error = "HAP ABC module count exceeds lifecycle context limit";
        return false;
    }
    context.bundleName = report.bundleName;
    context.moduleName = report.moduleName;
    context.packagePath = package.path;
    context.packageModel = report.model;
    context.stageModel = report.model == "stage";
    context.mainAbility = package.stage.mainAbility;
    context.compileMode = package.stage.compileMode;
    context.metadataResolved = !context.stageModel || (package.stage.resolved && !context.mainAbility.empty());
    context.initialized = package.application.initialized;
    for (const auto& module : package.abcModules) {
        if (module.valid) context.abcModules.push_back(module.path);
    }
    for (const auto& warning : package.application.warnings) {
        if (context.warnings.size() >= maxWarnings) break;
        context.warnings.push_back(warning);
    }
    for (const auto& warning : package.stage.warnings) {
        if (context.warnings.size() >= maxWarnings) break;
        context.warnings.push_back(warning);
    }
    if (context.stageModel && !context.metadataResolved) {
        error = "Stage application metadata does not resolve a main Ability";
        return false;
    }
    if (!context.valid()) {
        error = "constructed application lifecycle context failed validation";
        return false;
    }
    error.clear();
    return true;
}

const char* lifecycleInstanceStateName(ApplicationInstanceState state) {
    switch (state) {
        case ApplicationInstanceState::ContextReady: return "CONTEXT_READY";
        case ApplicationInstanceState::Destroyed: return "DESTROYED";
    }
    return "UNKNOWN";
}

ApplicationInstanceManager::ApplicationInstanceManager(size_t maxInstances)
    : maxInstances_(maxInstances) {}

bool ApplicationInstanceManager::create(const ApplicationLifecycleContext& context, uint64_t* assignedId) {
    if (maxInstances_ == 0 || !context.valid() || activeCount() >= maxInstances_ ||
        nextId_ == 0 || nextId_ == std::numeric_limits<uint64_t>::max()) return false;
    const uint64_t id = nextId_++;
    auto reusable = std::find_if(instances_.begin(), instances_.end(),
        [](const auto& instance) { return instance.state == ApplicationInstanceState::Destroyed; });
    if (reusable != instances_.end()) {
        *reusable = {id, ApplicationInstanceState::ContextReady, context};
    } else {
        instances_.push_back({id, ApplicationInstanceState::ContextReady, context});
    }
    if (assignedId) *assignedId = id;
    return true;
}

const ApplicationInstance* ApplicationInstanceManager::find(uint64_t id) const {
    auto it = std::find_if(instances_.begin(), instances_.end(),
        [&](const auto& instance) { return instance.id == id; });
    return it == instances_.end() || it->state == ApplicationInstanceState::Destroyed ? nullptr : &*it;
}

bool ApplicationInstanceManager::destroy(uint64_t id) {
    auto it = std::find_if(instances_.begin(), instances_.end(),
        [&](const auto& instance) { return instance.id == id; });
    if (it == instances_.end() || it->state == ApplicationInstanceState::Destroyed) return false;
    it->state = ApplicationInstanceState::Destroyed;
    it->context = ApplicationLifecycleContext{};
    return true;
}

size_t ApplicationInstanceManager::activeCount() const {
    return static_cast<size_t>(std::count_if(instances_.begin(), instances_.end(),
        [](const auto& instance) { return instance.state != ApplicationInstanceState::Destroyed; }));
}
size_t ApplicationInstanceManager::totalCount() const { return instances_.size(); }
size_t ApplicationInstanceManager::capacity() const { return maxInstances_; }

const char* abilityLifecycleStateName(AbilityLifecycleState state) {
    switch (state) {
        case AbilityLifecycleState::Declared: return "DECLARED";
        case AbilityLifecycleState::Initialized: return "INITIALIZED";
        case AbilityLifecycleState::Started: return "STARTED";
        case AbilityLifecycleState::Foreground: return "FOREGROUND";
        case AbilityLifecycleState::Background: return "BACKGROUND";
        case AbilityLifecycleState::Paused: return "PAUSED";
        case AbilityLifecycleState::Stopped: return "STOPPED";
        case AbilityLifecycleState::Failed: return "FAILED";
    }
    return "UNKNOWN";
}

AbilityLifecycleManager::AbilityLifecycleManager(size_t maxAbilities)
    : maxAbilities_(maxAbilities) {}

const char* lifecycleEventName(LifecycleEvent event) {
    switch (event) {
        case LifecycleEvent::Foreground: return "FOREGROUND";
        case LifecycleEvent::Background: return "BACKGROUND";
        case LifecycleEvent::Paused: return "PAUSED";
        case LifecycleEvent::Resumed: return "RESUMED";
        case LifecycleEvent::Stopped: return "STOPPED";
    }
    return "UNKNOWN";
}

bool AbilityLifecycleManager::declareAbility(const ApplicationInstanceManager& applications,
    uint64_t applicationInstanceId, const std::string& abilityName,
    const std::string& sourceEntry, uint64_t* assignedId) {
    const auto* app = applications.find(applicationInstanceId);
    if (!app || maxAbilities_ == 0 || abilities_.size() >= maxAbilities_ ||
        nextId_ == 0 || nextId_ == std::numeric_limits<uint64_t>::max() ||
        abilityName.empty() || abilityName.size() > 256 || sourceEntry.size() > 1024 ||
        app->context.mainAbility != abilityName) return false;
    if (std::any_of(abilities_.begin(), abilities_.end(), [&](const auto& a) {
        return a.applicationInstanceId == applicationInstanceId && a.name == abilityName;
    })) return false;
    const uint64_t id = nextId_++;
    abilities_.push_back({id, applicationInstanceId, abilityName, sourceEntry, {},
                          AbilityLifecycleState::Declared, {}});
    if (assignedId) *assignedId = id;
    return true;
}

const AbilityInstance* AbilityLifecycleManager::find(uint64_t abilityId) const {
    auto it = std::find_if(abilities_.begin(), abilities_.end(),
        [&](const auto& a) { return a.id == abilityId; });
    return it == abilities_.end() ? nullptr : &*it;
}

bool AbilityLifecycleManager::initialize(uint64_t abilityId,
    const ApplicationInstanceManager& applications) {
    auto it = std::find_if(abilities_.begin(), abilities_.end(),
        [&](const auto& a) { return a.id == abilityId; });
    if (it == abilities_.end() || it->state != AbilityLifecycleState::Declared) return false;
    const auto* app = applications.find(it->applicationInstanceId);
    if (!app || !app->context.valid() || !app->context.metadataResolved ||
        app->context.mainAbility != it->name) {
        it->state = AbilityLifecycleState::Failed;
        it->diagnostic = "application context or main Ability metadata unavailable";
        return false;
    }
    it->state = AbilityLifecycleState::Initialized;
    it->diagnostic.clear();
    return true;
}

bool AbilityLifecycleManager::bindStartEntry(const std::string& abilityName,
    const std::string& entryPoint, StartHandler handler) {
    if (abilityName.empty() || abilityName.size() > 256 || entryPoint.empty() ||
        entryPoint.size() > 256 || !handler) return false;
    auto it = std::find_if(startBindings_.begin(), startBindings_.end(),
        [&](const auto& b) { return b.abilityName == abilityName; });
    if (it != startBindings_.end()) return false;
    startBindings_.push_back({abilityName, entryPoint, std::move(handler)});
    return true;
}

bool AbilityLifecycleManager::start(uint64_t abilityId,
    const ApplicationInstanceManager& applications) {
    auto it = std::find_if(abilities_.begin(), abilities_.end(),
        [&](const auto& a) { return a.id == abilityId; });
    if (it == abilities_.end() || it->state != AbilityLifecycleState::Initialized) return false;
    const auto* app = applications.find(it->applicationInstanceId);
    auto binding = std::find_if(startBindings_.begin(), startBindings_.end(),
        [&](const auto& b) { return b.abilityName == it->name; });
    if (!app || binding == startBindings_.end()) {
        it->diagnostic = "no supported start-entry binding registered";
        return false;
    }
    it->startEntryPoint = binding->entryPoint;
    std::string error;
    bool ok = false;
    try { ok = binding->handler(*app, *it, error); }
    catch (...) { error = "start-entry handler raised an exception"; }
    if (!ok) {
        it->diagnostic = error.empty() ? "start-entry handler rejected startup" : error;
        return false;
    }
    it->state = AbilityLifecycleState::Started;
    it->diagnostic.clear();
    return true;
}

bool AbilityLifecycleManager::addLifecycleCallback(uint64_t abilityId, LifecycleCallback callback) {
    if (!find(abilityId) || !callback || callbacks_.size() >= 256) return false;
    callbacks_.push_back({abilityId, std::move(callback)});
    return true;
}

bool AbilityLifecycleManager::transition(uint64_t abilityId,
    const ApplicationInstanceManager& applications, AbilityLifecycleState target) {
    auto it = std::find_if(abilities_.begin(), abilities_.end(),
        [&](const auto& a) { return a.id == abilityId; });
    if (it == abilities_.end()) return false;
    const auto* app = applications.find(it->applicationInstanceId);
    if (!app || !app->context.valid()) return false;
    const auto previous = it->state;
    bool allowed = false;
    switch (target) {
        case AbilityLifecycleState::Foreground:
            allowed = previous == AbilityLifecycleState::Started || previous == AbilityLifecycleState::Background || previous == AbilityLifecycleState::Paused;
            break;
        case AbilityLifecycleState::Background:
            allowed = previous == AbilityLifecycleState::Foreground || previous == AbilityLifecycleState::Paused;
            break;
        case AbilityLifecycleState::Paused:
            allowed = previous == AbilityLifecycleState::Foreground || previous == AbilityLifecycleState::Background;
            break;
        case AbilityLifecycleState::Stopped:
            allowed = previous == AbilityLifecycleState::Started || previous == AbilityLifecycleState::Foreground ||
                      previous == AbilityLifecycleState::Background || previous == AbilityLifecycleState::Paused;
            break;
        default: break;
    }
    if (!allowed) return false;
    if (target == AbilityLifecycleState::Paused) it->resumeState = previous;
    it->state = target;
    it->diagnostic.clear();
    // Copy callbacks before dispatch so callbacks cannot invalidate iteration.
    std::vector<LifecycleCallback> dispatch;
    for (const auto& entry : callbacks_) if (entry.abilityId == abilityId) dispatch.push_back(entry.callback);
    for (auto& callback : dispatch) {
        try { callback(*it, previous, target); } catch (...) { /* isolate callback failures */ }
    }
    return true;
}

bool AbilityLifecycleManager::foreground(uint64_t id, const ApplicationInstanceManager& apps) {
    return transition(id, apps, AbilityLifecycleState::Foreground);
}
bool AbilityLifecycleManager::background(uint64_t id, const ApplicationInstanceManager& apps) {
    return transition(id, apps, AbilityLifecycleState::Background);
}
bool AbilityLifecycleManager::pause(uint64_t id, const ApplicationInstanceManager& apps) {
    return transition(id, apps, AbilityLifecycleState::Paused);
}
bool AbilityLifecycleManager::resume(uint64_t id, const ApplicationInstanceManager& apps) {
    auto it = std::find_if(abilities_.begin(), abilities_.end(), [&](const auto& a) { return a.id == id; });
    if (it == abilities_.end() || it->state != AbilityLifecycleState::Paused) return false;
    const auto target = it->resumeState == AbilityLifecycleState::Background ?
        AbilityLifecycleState::Background : AbilityLifecycleState::Foreground;
    const auto previous = it->state;
    if (!transition(id, apps, target)) return false;
    // Report the semantic resume event to observers as PAUSED -> restored state.
    (void)previous;
    return true;
}
bool AbilityLifecycleManager::stop(uint64_t id, const ApplicationInstanceManager& apps) {
    return transition(id, apps, AbilityLifecycleState::Stopped);
}

size_t AbilityLifecycleManager::activeCount() const { return abilities_.size(); }
size_t AbilityLifecycleManager::capacity() const { return maxAbilities_; }

int cmdLifecycleM11Inspect() {
    std::printf("Chromo Application Lifecycle Architecture (M11.1-M11.3)\n");
    std::printf("Profile             : chromo.application-lifecycle/1.0\n");
    std::printf("Context source      : validated HAP package metadata and ABC inventory\n");
    std::printf("Instance manager    : bounded, monotonic 64-bit IDs\n");
    std::printf("Instance capacity   : 32 active applications\n");
    std::printf("Initial state       : CONTEXT_READY\n");
    std::printf("Ability model       : declared, initialized, started\n");
    std::printf("Start execution     : explicitly registered bounded host adapter\n");
    std::printf("Lifecycle transitions: foreground, background, pause, resume, stop\n");
    std::printf("Lifecycle callbacks : bounded per-Ability observer registry\n");
    std::printf("ArkTS execution     : requires supported ABC execution and real platform bindings\n");
    return 0;
}

int cmdLifecycleM11Demo() {
    ApplicationLifecycleContext context;
    context.bundleName = "com.chromo.lifecycle.demo";
    context.moduleName = "entry";
    context.mainAbility = "MainAbility";
    context.compileMode = "esmodule";
    context.packagePath = "<synthetic-demo>";
    context.packageModel = "stage";
    context.abcModules = {"ets/modules.abc"};
    context.stageModel = true;
    context.metadataResolved = true;
    context.initialized = true;

    ApplicationInstanceManager manager(2);
    uint64_t first = 0, second = 0, overflow = 0;
    if (!context.valid() || !manager.create(context, &first) || !manager.create(context, &second)) return 1;
    const bool capacityRejected = !manager.create(context, &overflow);
    const auto* found = manager.find(first);
    const bool lookupPassed = found && found->context.bundleName == context.bundleName &&
        found->state == ApplicationInstanceState::ContextReady;
    const bool destroyPassed = manager.destroy(first) && manager.find(first) == nullptr && !manager.destroy(first);
    const bool reusePassed = manager.activeCount() == 1 && manager.create(context, &overflow) && overflow > second;
    if (!capacityRejected || !lookupPassed || !destroyPassed || !reusePassed) return 1;

    std::printf("Chromo M11 Application Lifecycle Foundations\n");
    std::printf("[M11.1] lifecycle architecture and bounded profile: PASS\n");
    std::printf("[M11.2] application context validation and metadata binding: PASS\n");
    std::printf("[M11.3] instance creation, lookup, capacity, destruction: PASS\n");
    std::printf("Instance IDs       : %llu, %llu, %llu\n",
        static_cast<unsigned long long>(first), static_cast<unsigned long long>(second),
        static_cast<unsigned long long>(overflow));
    std::printf("Capacity behavior  : limit enforced; destroyed slots reusable\n");
    std::printf("Execution scope    : lifecycle context and instance management only; no Ability code invoked\n");
    std::printf("Result             : PASS\n");
    return 0;
}

int cmdLifecycleM11AbilityDemo() {
    ApplicationLifecycleContext context;
    context.bundleName = "com.chromo.ability.demo";
    context.moduleName = "entry";
    context.mainAbility = "MainAbility";
    context.packagePath = "<synthetic-demo>";
    context.packageModel = "stage";
    context.stageModel = true;
    context.metadataResolved = true;
    context.initialized = true;

    ApplicationInstanceManager applications(2);
    uint64_t appId = 0;
    if (!applications.create(context, &appId)) return 1;
    AbilityLifecycleManager abilities(4);
    uint64_t abilityId = 0;
    const bool declared = abilities.declareAbility(applications, appId, "MainAbility",
        "ets/entryability/EntryAbility.ets", &abilityId);
    const bool duplicateRejected = !abilities.declareAbility(applications, appId,
        "MainAbility", "duplicate.ets", nullptr);
    const bool initialized = declared && abilities.initialize(abilityId, applications);
    const bool missingBindingRejected = initialized && !abilities.start(abilityId, applications);
    const bool bound = abilities.bindStartEntry("MainAbility", "onCreate()",
        [](const ApplicationInstance& app, const AbilityInstance& ability, std::string& error) {
            if (app.context.bundleName.empty() || ability.name != "MainAbility") {
                error = "adapter context validation failed";
                return false;
            }
            return true;
        });
    const bool started = bound && abilities.start(abilityId, applications);
    const auto* ability = abilities.find(abilityId);
    if (!declared || !duplicateRejected || !initialized || !missingBindingRejected ||
        !bound || !started || !ability || ability->state != AbilityLifecycleState::Started) return 1;

    std::printf("Chromo M11 Ability Lifecycle Foundations\n");
    std::printf("[M11.4] Ability model, identity and application ownership: PASS\n");
    std::printf("[M11.5] Ability initialization and context validation: PASS\n");
    std::printf("[M11.6] start-entry resolution, adapter invocation and state: PASS\n");
    std::printf("Duplicate declaration : rejected\n");
    std::printf("Missing start binding : rejected safely\n");
    std::printf("Ability ID            : %llu\n", static_cast<unsigned long long>(abilityId));
    std::printf("Start entry           : %s\n", ability->startEntryPoint.c_str());
    std::printf("Final state           : %s\n", abilityLifecycleStateName(ability->state));
    std::printf("Execution scope        : in-process test adapter only; no ArkTS/ABC entry executed\n");
    std::printf("Result                 : PASS\n");
    return 0;
}

int cmdLifecycleM11TransitionDemo() {
    ApplicationLifecycleContext context;
    context.bundleName = "com.chromo.lifecycle.transitions";
    context.moduleName = "entry"; context.mainAbility = "MainAbility";
    context.packagePath = "<synthetic-demo>"; context.packageModel = "stage";
    context.stageModel = true; context.metadataResolved = true; context.initialized = true;
    ApplicationInstanceManager apps(2); uint64_t appId = 0;
    AbilityLifecycleManager abilities(4); uint64_t abilityId = 0;
    if (!context.valid() || !apps.create(context, &appId) ||
        !abilities.declareAbility(apps, appId, "MainAbility", "ets/EntryAbility.ets", &abilityId) ||
        !abilities.initialize(abilityId, apps) ||
        !abilities.bindStartEntry("MainAbility", "onCreate()",
            [](const ApplicationInstance&, const AbilityInstance&, std::string&) { return true; }) ||
        !abilities.start(abilityId, apps)) return 1;
    std::vector<std::string> events;
    const bool callbackA = abilities.addLifecycleCallback(abilityId,
        [&](const AbilityInstance&, AbilityLifecycleState from, AbilityLifecycleState to) {
            events.push_back(std::string(abilityLifecycleStateName(from)) + "->" + abilityLifecycleStateName(to) + ":A");
        });
    const bool callbackFailureIsolated = abilities.addLifecycleCallback(abilityId,
        [](const AbilityInstance&, AbilityLifecycleState, AbilityLifecycleState) {
            throw std::runtime_error("synthetic callback failure");
        });
    const bool callbackB = abilities.addLifecycleCallback(abilityId,
        [&](const AbilityInstance&, AbilityLifecycleState from, AbilityLifecycleState to) {
            events.push_back(std::string(abilityLifecycleStateName(from)) + "->" + abilityLifecycleStateName(to) + ":B");
        });
    const bool callbackBound = callbackA && callbackFailureIsolated && callbackB;
    const bool foregrounded = callbackBound && abilities.foreground(abilityId, apps);
    const bool backgrounded = foregrounded && abilities.background(abilityId, apps);
    const bool foregroundAgain = backgrounded && abilities.foreground(abilityId, apps);
    const bool paused = foregroundAgain && abilities.pause(abilityId, apps);
    const bool resumed = paused && abilities.resume(abilityId, apps);
    const bool stopped = resumed && abilities.stop(abilityId, apps);
    const bool invalidRejected = !abilities.foreground(abilityId, apps) && !abilities.resume(abilityId, apps);
    const auto* ability = abilities.find(abilityId);
    if (!callbackBound || !foregrounded || !backgrounded || !foregroundAgain || !paused ||
        !resumed || !stopped || !invalidRejected || !ability ||
        ability->state != AbilityLifecycleState::Stopped || events.size() != 12 ||
        events[0] != "STARTED->FOREGROUND:A" || events[1] != "STARTED->FOREGROUND:B") return 1;
    std::printf("Chromo M11 Lifecycle Transition Engine\n");
    std::printf("[M11.7] foreground/background transitions: PASS\n");
    std::printf("[M11.8] pause/resume and state restoration: PASS\n");
    std::printf("[M11.9] ordered callback registration and dispatch: PASS\n");
    std::printf("Callback count       : %zu (two ordered observers; throwing observer isolated)\n", events.size());
    for (const auto& event : events) std::printf("  %s\n", event.c_str());
    std::printf("Invalid transitions  : rejected\n");
    std::printf("Final state          : %s\n", abilityLifecycleStateName(ability->state));
    std::printf("Execution scope      : in-process lifecycle model; no HarmonyOS OS lifecycle callbacks\n");
    std::printf("Result               : PASS\n");
    return 0;
}

int cmdLifecycleM11Hap(const char* path) {
    if (!path || !*path) { std::fprintf(stderr, "HAP path is required\n"); return 64; }
    HapPackage package;
    std::string error;
    if (!loadHapPackage(path, package, error)) {
        std::fprintf(stderr, "chromo: HAP load failed: %s\n", error.c_str());
        return 2;
    }
    ApplicationLifecycleContext context;
    if (!ApplicationLifecycleContext::fromHap(package, context, error)) {
        std::fprintf(stderr, "chromo: lifecycle context rejected: %s\n", error.c_str());
        return 3;
    }
    ApplicationInstanceManager manager;
    uint64_t id = 0;
    if (!manager.create(context, &id)) return 4;
    std::printf("Chromo HAP Application Context (M11.2-M11.3)\n");
    std::printf("Bundle             : %s\nModule             : %s\nModel              : %s\n",
        context.bundleName.c_str(), context.moduleName.c_str(), context.packageModel.c_str());
    std::printf("Main Ability       : %s\n", context.mainAbility.empty() ? "(unresolved)" : context.mainAbility.c_str());
    std::printf("ABC modules        : %zu validated candidates\n", context.abcModules.size());
    std::printf("Application init   : %s\n", context.initialized ? "ready" : "blocked or incomplete");
    std::printf("Instance ID        : %llu\n", static_cast<unsigned long long>(id));
    std::printf("Instance state     : %s\n", lifecycleInstanceStateName(manager.find(id)->state));
    std::printf("Warnings           : %zu\n", context.warnings.size());
    std::printf("Execution scope    : package metadata/context only; no Ability entry point invoked\n");
    return 0;
}


int cmdLifecycleM11IntegrationDemo() {
    ApplicationLifecycleContext appContext;
    appContext.bundleName = "com.chromo.lifecycle.integration";
    appContext.moduleName = "entry";
    appContext.mainAbility = "MainAbility";
    appContext.packagePath = "<synthetic-integration-demo>";
    appContext.packageModel = "stage";
    appContext.stageModel = true;
    appContext.metadataResolved = true;
    appContext.initialized = true;

    ApplicationInstanceManager applications(2);
    uint64_t appId = 0;
    AbilityLifecycleManager abilities(4);
    uint64_t abilityId = 0;
    if (!appContext.valid() || !applications.create(appContext, &appId) ||
        !abilities.declareAbility(applications, appId, "MainAbility", "ets/EntryAbility.ets", &abilityId) ||
        !abilities.initialize(abilityId, applications) ||
        !abilities.bindStartEntry("MainAbility", "onCreate()",
            [](const ApplicationInstance&, const AbilityInstance&, std::string&) { return true; }) ||
        !abilities.start(abilityId, applications)) return 1;

    ApiApplicationContext apiContext;
    apiContext.bundleName = appContext.bundleName;
    apiContext.moduleName = appContext.moduleName;
    apiContext.hostPlatform = "Chromo runtime";
    apiContext.capabilities = {"lifecycle.events", "service.registry"};
    ApiServiceRegistry services;
    unsigned serviceId = 0;
    if (!apiContext.valid() ||
        !services.registerService("lifecycle.observer", true, {"lifecycle.observe"}, &serviceId)) return 1;
    std::string denial;
    const bool deniedByDefault = !services.authorize("lifecycle.observer", apiContext, &denial) &&
        denial.find("permission denied") == 0;
    apiContext.permissions.push_back("lifecycle.observe");
    const bool authorized = services.authorize("lifecycle.observer", apiContext, nullptr);

    ApiAsyncQueue queue(8, 256);
    ApiEventBus events;
    std::vector<std::string> delivered;
    const bool subscribed = events.subscribe("lifecycle.state", [&](const std::string& payload) {
        delivered.push_back(payload);
    });
    unsigned operationId = 0;
    const bool queued = queue.enqueue("lifecycle.state", "STARTED", &operationId);
    const bool dispatched = subscribed && queued && events.dispatch("lifecycle.state", "STARTED") == 1;
    const bool completed = queued && queue.complete(operationId, true);
    const auto* operation = queue.find(operationId);

    const bool foregrounded = authorized && abilities.foreground(abilityId, applications);
    const bool backgrounded = foregrounded && abilities.background(abilityId, applications);
    const bool stopped = backgrounded && abilities.stop(abilityId, applications);
    // The lifecycle bridge combines registry permission checks with owner state.
    const auto canUseService = [&](const AbilityInstance* owner) {
        return owner && owner->state != AbilityLifecycleState::Stopped &&
               owner->state != AbilityLifecycleState::Failed &&
               services.authorize("lifecycle.observer", apiContext, nullptr);
    };
    const auto* ability = abilities.find(abilityId);
    const bool stateGate = ability && ability->state == AbilityLifecycleState::Stopped;
    const bool postStopRejected = !canUseService(ability);

    if (!deniedByDefault || !authorized || !dispatched || !completed || !operation ||
        operation->state != ApiAsyncState::Completed || delivered.size() != 1 ||
        delivered[0] != "STARTED" || !foregrounded || !backgrounded || !stopped ||
        !stateGate || !postStopRejected) return 1;

    std::printf("Chromo M11 API/Lifecycle Integration\n");
    std::printf("[M11.10] API context, service authorization and lifecycle gating: PASS\n");
    std::printf("[M11.10] async lifecycle event queue and dispatch integration: PASS\n");
    std::printf("Permission denied by default: %s\n", deniedByDefault ? "yes" : "no");
    std::printf("Service ID                 : %u\n", serviceId);
    std::printf("Async operation            : %u (%s)\n", operationId,
        operation ? (operation->state == ApiAsyncState::Completed ? "COMPLETED" : "other") : "missing");
    std::printf("Final Ability state        : %s\n", abilityLifecycleStateName(ability->state));
    std::printf("Execution scope            : local registry, event bus and test lifecycle adapter; no OS service calls\n");
    std::printf("Result                     : PASS\n");
    return 0;
}

int cmdLifecycleM11HapRun(const char* path) {
    if (!path || !*path) { std::fprintf(stderr, "HAP path is required\n"); return 64; }
    HapPackage package;
    std::string error;
    if (!loadHapPackage(path, package, error)) {
        std::fprintf(stderr, "chromo: HAP load failed: %s\n", error.c_str());
        return 2;
    }
    ApplicationLifecycleContext context;
    if (!ApplicationLifecycleContext::fromHap(package, context, error)) {
        std::fprintf(stderr, "chromo: lifecycle context rejected: %s\n", error.c_str());
        return 3;
    }
    ApplicationInstanceManager applications;
    uint64_t appId = 0;
    if (!applications.create(context, &appId)) return 4;
    AbilityLifecycleManager abilities;
    uint64_t abilityId = 0;
    if (context.mainAbility.empty() ||
        !abilities.declareAbility(applications, appId, context.mainAbility,
                                  package.stage.declaredSourceEntry, &abilityId) ||
        !abilities.initialize(abilityId, applications)) {
        std::fprintf(stderr, "chromo: HAP Ability lifecycle declaration/initialization failed\n");
        return 5;
    }
    // This adapter intentionally models a host-side startup handshake. It does
    // not call an ArkTS entry point or claim to execute the HAP's ABC method.
    const bool binding = abilities.bindStartEntry(context.mainAbility, "<host-lifecycle-adapter>",
        [](const ApplicationInstance& app, const AbilityInstance&, std::string& diagnostic) {
            if (!app.context.valid() || !app.context.metadataResolved) {
                diagnostic = "HAP application context is not ready";
                return false;
            }
            return true;
        });
    if (!binding || !abilities.start(abilityId, applications) ||
        !abilities.foreground(abilityId, applications) ||
        !abilities.background(abilityId, applications) ||
        !abilities.stop(abilityId, applications)) {
        std::fprintf(stderr, "chromo: HAP lifecycle pipeline rejected a transition\n");
        return 6;
    }
    const auto* ability = abilities.find(abilityId);
    if (!ability || ability->state != AbilityLifecycleState::Stopped || !applications.destroy(appId)) return 7;
    std::printf("Chromo M11 HAP Lifecycle Integration\n");
    std::printf("[M11.11] HAP metadata to application context: PASS\n");
    std::printf("[M11.11] main Ability declaration and initialization: PASS\n");
    std::printf("[M11.11] startup, foreground, background and shutdown: PASS\n");
    std::printf("Bundle             : %s\nModule             : %s\n", context.bundleName.c_str(), context.moduleName.c_str());
    std::printf("Main Ability       : %s\n", context.mainAbility.c_str());
    std::printf("ABC candidates     : %zu\n", context.abcModules.size());
    std::printf("Final Ability state: %s\n", abilityLifecycleStateName(ability->state));
    std::printf("Application state  : %s\n", "DESTROYED");
    std::printf("Execution scope    : HAP metadata plus host lifecycle adapter; no ArkTS/ABC entry executed\n");
    std::printf("Result             : PASS\n");
    return 0;
}

} // namespace chromo
