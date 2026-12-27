#include "chromo/ability_api.h"
#include <cstdio>
#include <string>

namespace chromo {
namespace {
enum class AbilityState { Created, Foreground, Background, Terminated };
const char* stateName(AbilityState s) {
    switch (s) {
        case AbilityState::Created: return "CREATED";
        case AbilityState::Foreground: return "FOREGROUND";
        case AbilityState::Background: return "BACKGROUND";
        case AbilityState::Terminated: return "TERMINATED";
    }
    return "UNKNOWN";
}
class AbilityContext {
public:
    AbilityContext(std::string b, std::string m, std::string a)
        : bundle_(std::move(b)), module_(std::move(m)), ability_(std::move(a)) {}
    bool create() { if (state_ != AbilityState::Created || created_) return false; created_ = true; return true; }
    bool foreground() {
        if (!created_ || state_ == AbilityState::Terminated || state_ == AbilityState::Foreground) return false;
        state_ = AbilityState::Foreground; return true;
    }
    bool background() {
        if (state_ != AbilityState::Foreground) return false;
        state_ = AbilityState::Background; return true;
    }
    bool terminate() {
        if (!created_ || state_ == AbilityState::Terminated) return false;
        state_ = AbilityState::Terminated; return true;
    }
    AbilityState state() const { return state_; }
    const std::string& bundle() const { return bundle_; }
    const std::string& module() const { return module_; }
    const std::string& ability() const { return ability_; }
private:
    std::string bundle_, module_, ability_;
    AbilityState state_ = AbilityState::Created;
    bool created_ = false;
};
}
int cmdAbilityInspect() {
    std::printf("HarmonyOS Application and Ability API Foundation (M3.3)\n");
    std::printf("ApplicationContext : native metadata container\n");
    std::printf("AbilityContext     : native lifecycle state model\n");
    std::printf("Lifecycle states   : CREATED, FOREGROUND, BACKGROUND, TERMINATED\n");
    std::printf("Transitions        : create -> foreground <-> background -> terminate\n");
    std::printf("ArkTS callable     : no\n");
    std::printf("System integration : not implemented\n");
    return 0;
}
int cmdAbilityDemo(const std::string& bundle, const std::string& module, const std::string& ability) {
    if (bundle.empty() || module.empty() || ability.empty()) {
        std::fprintf(stderr, "Bundle, module, and ability must be non-empty.\n"); return 64;
    }
    AbilityContext ctx(bundle, module, ability);
    std::printf("Chromo Ability lifecycle foundation (M3.3)\n");
    std::printf("Bundle : %s\nModule : %s\nAbility: %s\n", ctx.bundle().c_str(), ctx.module().c_str(), ctx.ability().c_str());
    if (!ctx.create()) return 1;
    std::printf("  create     -> %s\n", stateName(ctx.state()));
    if (!ctx.foreground()) return 1;
    std::printf("  foreground -> %s\n", stateName(ctx.state()));
    if (!ctx.background()) return 1;
    std::printf("  background -> %s\n", stateName(ctx.state()));
    if (!ctx.foreground()) return 1;
    std::printf("  foreground -> %s\n", stateName(ctx.state()));
    if (!ctx.terminate()) return 1;
    std::printf("  terminate  -> %s\n", stateName(ctx.state()));
    std::printf("Result : lifecycle sequence passed\n");
    std::printf("Note   : native foundation demo only; no ArkTS execution or OS Ability service integration\n");
    return 0;
}
}
