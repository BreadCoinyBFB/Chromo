#pragma once
#include <string>
#include <vector>

namespace chromo::runtime {
// M17.10 boundary: an ArkUI session may only be marked ready after the real
// Ace libraries and pinned public API surfaces have been resolved. This is a
// state gate, not a mock component tree or a substitute renderer.
struct ArkUiExecutionEvidence {
    bool aceLibrariesLoaded = false;
    bool arkAbilityContextBound = false;
    bool declarativeFrontendBound = false;
    bool componentTreeCreatedByAce = false;
    std::vector<std::string> missing;
    bool ready() const noexcept {
        return aceLibrariesLoaded && arkAbilityContextBound &&
               declarativeFrontendBound && componentTreeCreatedByAce;
    }
};

inline bool validateArkUiExecutionEvidence(const ArkUiExecutionEvidence& e,
                                           std::string& error) {
    if (e.ready()) { error.clear(); return true; }
    error = "M17.10 ArkUI execution is not ready; missing genuine Ace/Ark evidence";
    for (const auto& item : e.missing) error += ": " + item;
    if (!e.aceLibrariesLoaded) error += ": Ace libraries not loaded";
    if (!e.arkAbilityContextBound) error += ": Ark Ability context not bound";
    if (!e.declarativeFrontendBound) error += ": Declarative frontend not bound";
    if (!e.componentTreeCreatedByAce) error += ": Ace-created component tree not confirmed";
    return false;
}
} // namespace chromo::runtime
