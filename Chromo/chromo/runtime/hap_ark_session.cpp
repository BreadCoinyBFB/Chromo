#include "chromo/hap_ark_session.h"
#include "chromo/zip.h"
#include <algorithm>

namespace chromo {
EmbeddedArkResult HapArkApplicationSession::start(const HapPackage& package, std::string& error) {
    shutdown();
    error.clear();
    if (package.path.empty() || package.inspection.model != "stage" ||
        package.inspection.bundleName.empty() || package.inspection.moduleName.empty()) {
        error = "M14.10 requires a loaded stage-model HAP with bundle and module identity";
        lastResult_ = EmbeddedArkResult{};
        lastResult_.diagnostic = error;
        return lastResult_;
    }

    const AbcModuleRecord* selected = nullptr;
    for (const auto& module : package.abcModules) {
        if (module.logicalName == "ets/modules.abc" && module.valid) {
            selected = &module;
            break;
        }
    }
    if (!selected) {
        error = "M14.10 could not resolve a valid ets/modules.abc entry module";
        lastResult_ = EmbeddedArkResult{};
        lastResult_.diagnostic = error;
        return lastResult_;
    }
    if (package.stage.normalizedSourceEntry.empty()) {
        error = "M14.10 stage metadata has no normalized Ability source entry";
        lastResult_ = EmbeddedArkResult{};
        lastResult_.diagnostic = error;
        return lastResult_;
    }

    ZipArchive archive;
    if (!archive.open(package.path, error)) {
        lastResult_ = EmbeddedArkResult{};
        lastResult_.diagnostic = "M14.10 cannot reopen HAP archive: " + error;
        return lastResult_;
    }
    const ZipEntry* entry = archive.find(selected->path);
    if (!entry || !archive.read(*entry, abc_, error)) {
        if (error.empty()) error = "M14.10 ABC member is absent from HAP archive";
        lastResult_ = EmbeddedArkResult{};
        lastResult_.diagnostic = error;
        abc_.clear();
        return lastResult_;
    }

    // The session owns both the decoded ABC and the EcmaVM. This object must
    // remain alive for the foreground application's lifetime.
    lastResult_ = ark_.execute(abc_, selected->logicalName,
        package.inspection.bundleName, package.inspection.moduleName,
        package.path, package.stage.normalizedSourceEntry);
    active_ = lastResult_.available && lastResult_.initialized && lastResult_.executed;
    if (!active_) error = lastResult_.diagnostic;
    return lastResult_;
}

void HapArkApplicationSession::shutdown() noexcept {
    ark_.shutdown();
    abc_.clear();
    active_ = false;
}
}
