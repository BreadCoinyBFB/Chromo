#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include "chromo/hap.h"

namespace chromo {

struct LifecycleArchitectureProfile {
    std::string name;
    unsigned majorVersion = 1;
    unsigned minorVersion = 0;
    size_t maxInstances = 32;
    size_t maxAbcModulesPerContext = 64;
    size_t maxWarnings = 128;
};

struct ApplicationLifecycleContext {
    std::string bundleName;
    std::string moduleName;
    std::string mainAbility;
    std::string compileMode;
    std::string packagePath;
    std::string packageModel;
    std::vector<std::string> abcModules;
    std::vector<std::string> warnings;
    bool stageModel = false;
    bool metadataResolved = false;
    bool initialized = false;

    bool valid() const;
    static bool fromHap(const HapPackage& package,
                        ApplicationLifecycleContext& context,
                        std::string& error,
                        size_t maxAbcModules = 64,
                        size_t maxWarnings = 128);
};

enum class ApplicationInstanceState { ContextReady, Destroyed };
const char* lifecycleInstanceStateName(ApplicationInstanceState state);

struct ApplicationInstance {
    uint64_t id = 0;
    ApplicationInstanceState state = ApplicationInstanceState::ContextReady;
    ApplicationLifecycleContext context;
};

class ApplicationInstanceManager {
public:
    explicit ApplicationInstanceManager(size_t maxInstances = 32);
    bool create(const ApplicationLifecycleContext& context, uint64_t* assignedId = nullptr);
    const ApplicationInstance* find(uint64_t id) const;
    bool destroy(uint64_t id);
    size_t activeCount() const;
    size_t totalCount() const;
    size_t capacity() const;
private:
    size_t maxInstances_;
    uint64_t nextId_ = 1;
    std::vector<ApplicationInstance> instances_;
};

enum class AbilityLifecycleState { Declared, Initialized, Started, Foreground, Background, Paused, Stopped, Failed };
const char* abilityLifecycleStateName(AbilityLifecycleState state);

struct AbilityInstance {
    uint64_t id = 0;
    uint64_t applicationInstanceId = 0;
    std::string name;
    std::string sourceEntry;
    std::string startEntryPoint;
    AbilityLifecycleState state = AbilityLifecycleState::Declared;
    std::string diagnostic;
    AbilityLifecycleState resumeState = AbilityLifecycleState::Foreground;
};

enum class LifecycleEvent { Foreground, Background, Paused, Resumed, Stopped };
const char* lifecycleEventName(LifecycleEvent event);

class AbilityLifecycleManager {
public:
    using StartHandler = std::function<bool(const ApplicationInstance&, const AbilityInstance&, std::string&)>;
    using LifecycleCallback = std::function<void(const AbilityInstance&, AbilityLifecycleState, AbilityLifecycleState)>;
    explicit AbilityLifecycleManager(size_t maxAbilities = 64);
    bool declareAbility(const ApplicationInstanceManager& applications,
                        uint64_t applicationInstanceId, const std::string& abilityName,
                        const std::string& sourceEntry, uint64_t* assignedId = nullptr);
    const AbilityInstance* find(uint64_t abilityId) const;
    bool initialize(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool bindStartEntry(const std::string& abilityName, const std::string& entryPoint,
                        StartHandler handler);
    bool start(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool foreground(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool background(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool pause(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool resume(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool stop(uint64_t abilityId, const ApplicationInstanceManager& applications);
    bool addLifecycleCallback(uint64_t abilityId, LifecycleCallback callback);
    size_t activeCount() const;
    size_t capacity() const;
private:
    struct StartBinding { std::string abilityName; std::string entryPoint; StartHandler handler; };
    size_t maxAbilities_;
    uint64_t nextId_ = 1;
    std::vector<AbilityInstance> abilities_;
    std::vector<StartBinding> startBindings_;
    struct CallbackBinding { uint64_t abilityId; LifecycleCallback callback; };
    std::vector<CallbackBinding> callbacks_;
    bool transition(uint64_t abilityId, const ApplicationInstanceManager& applications,
                    AbilityLifecycleState target);
};

int cmdLifecycleM11Inspect();
int cmdLifecycleM11Demo();
int cmdLifecycleM11Hap(const char* path);
int cmdLifecycleM11AbilityDemo();
int cmdLifecycleM11TransitionDemo();
int cmdLifecycleM11IntegrationDemo();
int cmdLifecycleM11HapRun(const char* path);

} // namespace chromo
