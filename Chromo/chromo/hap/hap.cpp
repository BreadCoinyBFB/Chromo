#include "chromo/hap.h"
#include <algorithm>
#include "chromo/abc.h"
#include "chromo/elfdeps.h"
#include "chromo/json5.h"
#include "chromo/zip.h"
#include <cctype>
#include <limits>
#include <unordered_set>
namespace chromo {
static bool startsWith(const std::string& s, const char* p) { return s.rfind(p, 0) == 0; }
static bool endsWith(const std::string& s, const char* p) { std::string t(p); return s.size() >= t.size() && s.compare(s.size() - t.size(), t.size(), t) == 0; }
static bool isOhosSystemLibrary(const std::string& name) { return endsWith(name, ".z.so"); }

bool inspectHap(const std::string& path, HapReport& r, std::string& err) {
    ZipArchive z;
    if (!z.open(path, err)) return false;
    r.validZip = true; r.model = "unknown";
    for (const auto& e : z.entries()) {
        const std::string& n = e.name;
        if (endsWith(n, ".abc")) {
            r.abc.push_back(n);
            AbcInfo ai; ai.path = n;
            std::vector<uint8_t> bytes; std::string readErr;
            if (!z.read(e, bytes, readErr)) ai.error = "cannot extract ABC: " + readErr;
            else {
                AbcHeader h; std::string abcErr;
                if (readAbcHeader(bytes, h, abcErr)) { ai.valid = true; ai.version = abcVersionString(h); ai.fileSize = h.fileSize; }
                else ai.error = abcErr;
            }
            r.abcInfo.push_back(ai);
        } else if (endsWith(n, ".so")) {
            r.nativeLibs.push_back(n);
            NativeLibraryInfo ni; ni.path = n;
            std::vector<uint8_t> bytes; std::string readErr;
            if (!z.read(e, bytes, readErr)) ni.error = "cannot extract ELF: " + readErr;
            else {
                ElfDependencyInfo elf = inspectElfDependencies(bytes);
                if (!elf.ok) ni.error = elf.error;
                else {
                    ni.validElf = true; ni.architecture = elf.architecture; ni.needed = elf.needed;
                    for (const auto& dep : elf.needed) if (isOhosSystemLibrary(dep)) ni.ohosSystemNeeded.push_back(dep);
                }
            }
            r.nativeInfo.push_back(ni);
            if (n.find("arm64-v8a") == std::string::npos)
                r.warnings.push_back("native library is outside arm64-v8a: " + n);
        } else if (startsWith(n, "resources/") || n == "resources.index") r.resources.push_back(n);
    }
    const char* cands[] = {"module.json", "module.json5", "config.json"};
    const ZipEntry* meta = nullptr;
    for (auto c : cands) if ((meta = z.find(c))) { r.metadataFile = c; break; }
    if (!meta) { r.warnings.push_back("no module.json/module.json5/config.json found"); return true; }
    std::vector<uint8_t> data; std::string e2;
    if (!z.read(*meta, data, e2)) { err = "reading " + r.metadataFile + ": " + e2; return false; }
    JVal root; std::string text(data.begin(), data.end());
    if (!parseJson5(text, root, e2)) { err = r.metadataFile + ": " + e2; return false; }
    if (r.metadataFile == "config.json") {
        r.model = "fa";
        r.unsupported.push_back("FA (Feature Ability) model: Chromo targets the Stage model only");
    } else r.model = "stage";
    if (auto app = root.get("app")) {
        if (auto v = app->get("bundleName")) r.bundleName = v->str();
        if (auto v = app->get("versionName")) r.versionName = v->str();
    }
    if (auto m = root.get("module")) {
        if (auto v = m->get("name")) r.moduleName = v->str();
        if (auto v = m->get("type")) r.moduleType = v->str();
        if (auto v = m->get("mainElement")) r.mainElement = v->str();
        if (auto v = m->get("compileMode")) r.compileMode = v->str();
        if (auto v = m->get("deviceTypes")) for (auto& d : v->a) r.deviceTypes.push_back(d.str());
        if (auto v = m->get("abilities")) for (auto& a : v->a) {
            const JVal* n = a.get("name");
            if (n) {
                r.abilities.push_back(n->str());
                StageAbility ability;
                ability.name = n->str();
                if (auto src = a.get("srcEntry")) ability.srcEntry = src->str();
                if (auto type = a.get("type")) ability.type = type->str();
                r.abilityEntries.push_back(ability);
                if (n->str() == r.mainElement) {
                    r.entryAbility = n->str();
                    if (auto src = a.get("srcEntry")) r.entrySrcEntry = src->str();
                }
            }
        }
        if (r.model == "stage" && !m->get("abilities") && r.moduleType == "entry")
            r.warnings.push_back("entry module declares no abilities");
        if (m->get("extensionAbilities")) r.unsupported.push_back("ExtensionAbility declared (not supported until later milestones)");
        if (m->get("requestPermissions")) r.warnings.push_back("requestPermissions declared (permission model not implemented)");
    } else if (r.model == "stage") r.warnings.push_back("metadata has no 'module' object");
    if (r.abc.empty()) r.unsupported.push_back("no .abc bytecode in package");
    for (const auto& ai : r.abcInfo) if (!ai.valid)
        r.warnings.push_back("ABC header could not be validated: " + ai.path + ": " + ai.error);
    for (const auto& ni : r.nativeInfo) {
        if (!ni.validElf) r.warnings.push_back("native library ELF analysis failed: " + ni.path + ": " + ni.error);
        for (const auto& dep : ni.ohosSystemNeeded)
            r.unsupported.push_back("OpenHarmony system library dependency: " + ni.path + " -> " + dep);
    }
    return true;
}


static bool safePackageMember(const std::string& raw, std::string& err) {
    if (raw.empty()) { err = "empty ZIP member name"; return false; }
    if (raw.front() == '/' || raw.front() == '\\') {
        err = "absolute ZIP member path is not allowed: " + raw; return false;
    }
    if (raw.find('\\') != std::string::npos) {
        err = "backslash in ZIP member path is not allowed: " + raw; return false;
    }
    if (raw.size() >= 2 && std::isalpha(static_cast<unsigned char>(raw[0])) && raw[1] == ':') {
        err = "drive-qualified ZIP member path is not allowed: " + raw; return false;
    }
    size_t begin = 0;
    while (begin <= raw.size()) {
        size_t end = raw.find('/', begin);
        if (end == std::string::npos) end = raw.size();
        const std::string part = raw.substr(begin, end - begin);
        if (part == "..") { err = "parent traversal in ZIP member path is not allowed: " + raw; return false; }
        if (part == ".") { err = "dot component in ZIP member path is not allowed: " + raw; return false; }
        if (part.empty() && end != raw.size()) { err = "empty ZIP member path component: " + raw; return false; }
        if (end == raw.size()) break;
        begin = end + 1;
    }
    return true;
}

bool loadHapPackage(const std::string& path, HapPackage& package,
                    std::string& err) {
    package = HapPackage{};
    ZipArchive archive;
    if (!archive.open(path, err)) return false;
    if (archive.entries().empty()) { err = "HAP package contains no ZIP members"; return false; }

    std::unordered_set<std::string> names;
    for (const auto& entry : archive.entries()) {
        if (!safePackageMember(entry.name, err)) return false;
        if (!names.insert(entry.name).second) {
            err = "duplicate ZIP member: " + entry.name; return false;
        }
        const bool directory = !entry.name.empty() && entry.name.back() == '/';
        if (directory) continue;
        if (package.totalUncompressedBytes > std::numeric_limits<uint64_t>::max() - entry.usize) {
            err = "package uncompressed size overflows 64-bit accounting"; return false;
        }
        ++package.fileCount;
        package.totalUncompressedBytes += entry.usize;
        if (endsWith(entry.name, ".abc")) ++package.abcCount;
        if (endsWith(entry.name, ".so")) ++package.nativeLibraryCount;
        if (entry.name == "resources.index" || startsWith(entry.name, "resources/"))
            ++package.resourceCount;
        package.members.push_back(entry.name);
    }
    if (package.fileCount == 0) { err = "HAP package contains no files"; return false; }

    if (!inspectHap(path, package.inspection, err)) return false;
    if (package.inspection.metadataFile.empty()) {
        err = "HAP package has no supported module metadata (module.json, module.json5, or config.json)";
        return false;
    }
    if (package.inspection.model == "unknown") {
        err = "HAP package model could not be identified"; return false;
    }
    package.path = path;
    if (package.inspection.model == "stage") {
        if (!resolveStageMetadata(package, err)) return false;
    }

    // M2.4: attach the resource inventory and decoded RestoolV2 index to the
    // package. Resource-index failures are non-fatal to package loading: apps
    // without an index can still be inspected and their other members loaded.
    std::string resourceError;
    if (!inspectHapResources(path, package.resourceReport, resourceError)) {
        package.resourceReport.resourceIndexError = resourceError;
    }

    // M2.5: build a package-local native-library registry and classify every
    // DT_NEEDED edge. This is inspection only: no library is loaded or executed.
    auto baseName = [](const std::string& value) {
        const size_t slash = value.find_last_of('/');
        return slash == std::string::npos ? value : value.substr(slash + 1);
    };
    std::unordered_set<std::string> packagedNativeNames;
    for (const auto& info : package.inspection.nativeInfo)
        packagedNativeNames.insert(baseName(info.path));
    const auto isPlatformLibrary = [](const std::string& name) {
        static const char* known[] = {"libc.so", "libm.so", "libdl.so", "liblog.so",
            "libz.so", "libandroid.so", "libEGL.so", "libGLESv2.so", "libGLESv3.so",
            "libOpenSLES.so", "libvulkan.so"};
        for (const char* item : known) if (name == item) return true;
        return false;
    };
    for (const auto& info : package.inspection.nativeInfo) {
        NativeLibraryRecord record;
        record.path = info.path;
        record.fileName = baseName(info.path);
        record.validElf = info.validElf;
        record.architecture = info.architecture;
        record.error = info.error;
        size_t abiAt = info.path.find("/libs/");
        size_t abiPrefix = 6;
        if (abiAt == std::string::npos && info.path.rfind("libs/", 0) == 0) {
            abiAt = 0;
            abiPrefix = 5;
        }
        if (abiAt != std::string::npos) {
            const size_t start = abiAt + abiPrefix;
            const size_t end = info.path.find('/', start);
            if (end != std::string::npos) record.abiDirectory = info.path.substr(start, end - start);
        }
        if (record.validElf && record.abiDirectory == "arm64-v8a") {
            record.architectureMatchesAbi = record.architecture == "AArch64";
            if (!record.architectureMatchesAbi) ++package.nativeRegistry.architectureMismatches;
        } else if (record.validElf && record.abiDirectory == "armeabi-v7a") {
            record.architectureMatchesAbi = record.architecture == "ARM";
            if (!record.architectureMatchesAbi) ++package.nativeRegistry.architectureMismatches;
        } else if (record.validElf && record.abiDirectory == "x86_64") {
            record.architectureMatchesAbi = record.architecture == "x86_64";
            if (!record.architectureMatchesAbi) ++package.nativeRegistry.architectureMismatches;
        } else if (record.validElf && record.abiDirectory == "x86") {
            record.architectureMatchesAbi = record.architecture == "x86";
            if (!record.architectureMatchesAbi) ++package.nativeRegistry.architectureMismatches;
        }
        if (info.validElf) for (const auto& dep : info.needed) {
            NativeDependencyRecord edge;
            edge.name = dep;
            if (packagedNativeNames.count(baseName(dep))) {
                edge.resolution = "packaged";
                ++package.nativeRegistry.packagedDependencies;
            } else if (isOhosSystemLibrary(dep)) {
                edge.resolution = "OpenHarmony system";
                ++package.nativeRegistry.openHarmonyDependencies;
            } else if (isPlatformLibrary(dep)) {
                edge.resolution = "platform system";
                ++package.nativeRegistry.platformDependencies;
            } else {
                edge.resolution = "unresolved";
                ++package.nativeRegistry.unresolvedDependencies;
            }
            record.dependencies.push_back(std::move(edge));
        }
        package.nativeRegistry.libraries.push_back(std::move(record));
    }

    // M2.3: create a stable package-level registry from the ABC headers already
    // validated by inspectHap(). Role labels are path conventions, not symbol
    // or source-map claims.
    for (const auto& info : package.inspection.abcInfo) {
        AbcModuleRecord module;
        module.path = info.path;
        module.version = info.version;
        module.fileSize = info.fileSize;
        module.valid = info.valid;
        const size_t slash = info.path.find_last_of('/');
        const std::string base = slash == std::string::npos ? info.path : info.path.substr(slash + 1);
        module.logicalName = base.substr(0, base.size() >= 4 ? base.size() - 4 : base.size());
        if (base == "modules.abc") {
            module.role = "application module bundle";
        } else if (base == "widgets.abc") {
            module.role = "widget module bundle";
        } else if (info.path.rfind("ets/", 0) == 0) {
            module.role = "ETS bytecode module";
        } else {
            module.role = "packaged Ark bytecode";
        }
        module.entryCandidate = package.stage.applicable && package.stage.resolved &&
                                package.stage.compileMode == "esmodule" &&
                                info.path.rfind("ets/", 0) == 0 && info.valid;
        if (!info.valid) {
            module.mappingStatus = "rejected";
            module.note = info.error;
        } else if (module.entryCandidate) {
            module.mappingStatus = "candidate only";
            module.note = "ETS module bundle is a candidate for the Stage entry; ABC symbol/source-map mapping is not implemented";
        } else {
            module.mappingStatus = "discovered";
            module.note = "package member and ABC header validated; application source mapping not established";
        }
        package.abcModules.push_back(std::move(module));
    }
    std::string initError;
    initializeApplication(package, initError);
    return true;
}

static bool normalizeStageMember(const std::string& declared, std::string& normalized,
                                 std::string& err) {
    if (declared.empty()) { err = "Stage srcEntry is empty"; return false; }
    if (declared.front() == '/' || declared.front() == '\\' ||
        declared.find('\\') != std::string::npos ||
        (declared.size() >= 2 && std::isalpha(static_cast<unsigned char>(declared[0])) && declared[1] == ':')) {
        err = "Stage srcEntry must be a package-relative path: " + declared;
        return false;
    }
    size_t pos = 0;
    while (pos < declared.size() && declared.compare(pos, 2, "./") == 0) pos += 2;
    std::string tail = declared.substr(pos);
    if (tail.empty()) { err = "Stage srcEntry resolves to an empty path"; return false; }
    size_t begin = 0;
    while (begin <= tail.size()) {
        size_t end = tail.find('/', begin);
        if (end == std::string::npos) end = tail.size();
        std::string part = tail.substr(begin, end - begin);
        if (part.empty() || part == "." || part == "..") {
            err = "Stage srcEntry contains an unsafe path component: " + declared;
            return false;
        }
        if (end == tail.size()) break;
        begin = end + 1;
    }
    normalized = tail;
    return true;
}

bool resolveStageMetadata(HapPackage& package, std::string& err) {
    package.stage = StageResolution{};
    const HapReport& report = package.inspection;
    if (report.model != "stage") return true;
    StageResolution& out = package.stage;
    out.applicable = true;
    out.moduleType = report.moduleType;
    out.compileMode = report.compileMode;
    out.mainElement = report.mainElement;
    out.mainAbility = report.entryAbility;
    out.declaredSourceEntry = report.entrySrcEntry;
    out.abilities = report.abilityEntries;

    if (out.moduleType.empty()) out.warnings.push_back("module.type is not declared");
    if (out.compileMode.empty()) out.warnings.push_back("module.compileMode is not declared");
    if (out.mainElement.empty()) {
        out.warnings.push_back("module.mainElement is not declared; no main Ability can be selected");
        return true;
    }
    if (out.mainAbility.empty()) {
        out.warnings.push_back("mainElement '" + out.mainElement + "' does not match a declared Ability");
        return true;
    }
    if (out.declaredSourceEntry.empty()) {
        out.warnings.push_back("main Ability '" + out.mainAbility + "' has no srcEntry");
        return true;
    }
    if (!normalizeStageMember(out.declaredSourceEntry, out.normalizedSourceEntry, err)) return false;
    out.sourceMemberPresent = std::find(package.members.begin(), package.members.end(), out.normalizedSourceEntry) != package.members.end();
    if (!out.sourceMemberPresent) {
        out.warnings.push_back("srcEntry '" + out.normalizedSourceEntry + "' is not stored as a source file in this HAP; compiled ABC modules may provide its code");
    }
    out.resolved = true;
    return true;
}


bool initializeApplication(HapPackage& package, std::string& err) {
    (void)err;
    ApplicationInitialization out;
    out.attempted = true;
    out.bundleName = package.inspection.bundleName;
    out.moduleName = package.inspection.moduleName;
    out.mainAbility = package.stage.mainAbility;
    out.compileMode = package.stage.compileMode;

    if (!package.stage.applicable) {
        out.blockers.push_back("application initialization currently supports Stage-model HAPs only");
    } else if (!package.stage.resolved || package.stage.mainAbility.empty()) {
        out.blockers.push_back("Stage main Ability could not be resolved");
    }

    for (const auto& module : package.abcModules) {
        if (module.valid) out.boundAbcCandidates.push_back(module.path);
    }
    if (out.boundAbcCandidates.empty())
        out.blockers.push_back("no validated ABC module is available for the application context");
    else
        out.warnings.push_back("ABC files are bound as module candidates only; Ability symbols and entry code are not resolved");

    out.resourcesAttached = package.resourceReport.hasResourceIndex &&
                            package.resourceReport.resourceIndexDecoded;
    if (!out.resourcesAttached)
        out.warnings.push_back("resource index is unavailable or invalid; resource access is not fully initialized");

    const auto& registry = package.nativeRegistry;
    bool nativeOk = true;
    for (const auto& lib : registry.libraries) {
        if (!lib.validElf) {
            nativeOk = false;
            out.warnings.push_back("native library could not be validated: " + lib.path);
        }
        if (lib.validElf && !lib.abiDirectory.empty() && !lib.architectureMatchesAbi) {
            nativeOk = false;
            out.warnings.push_back("native library ABI does not match its ELF architecture: " + lib.path);
        }
    }
    if (registry.unresolvedDependencies != 0) {
        nativeOk = false;
        out.warnings.push_back(std::to_string(registry.unresolvedDependencies) + " native dependency edge(s) are unresolved");
    }
    if (registry.architectureMismatches != 0) nativeOk = false;
    out.nativePreflightPassed = nativeOk;
    if (!nativeOk)
        out.warnings.push_back("native libraries remain registered but will not be loaded during M2.6");
    else if (!registry.libraries.empty())
        out.warnings.push_back("native dependency preflight is metadata-only; no library was loaded");

    out.initialized = out.blockers.empty();
    out.hasWarnings = !out.warnings.empty();
    if (!out.blockers.empty()) out.state = "blocked";
    else if (out.hasWarnings) out.state = "initialized with warnings";
    else out.state = "initialized";
    package.application = std::move(out);
    return package.application.initialized;
}

static std::string resourceCategory(const std::string& path) {
    std::string lower = path;
    for (char& c : lower)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    auto has = [&](const char* value) {
        return lower.find(value) != std::string::npos;
    };
    auto ext = [&](const char* value) {
        const std::string suffix(value);
        return lower.size() >= suffix.size() &&
               lower.compare(lower.size() - suffix.size(), suffix.size(), suffix) == 0;
    };

    if (has("/rawfile/")) return "rawfile";
    if (ext(".png") || ext(".jpg") || ext(".jpeg") || ext(".webp") ||
        ext(".gif") || ext(".bmp") || ext(".svg") || ext(".heic"))
        return "image";
    if (ext(".mp3") || ext(".wav") || ext(".ogg") || ext(".aac") ||
        ext(".m4a") || ext(".flac") || ext(".mp4") || ext(".m4v") ||
        ext(".webm") || ext(".3gp") || ext(".avi"))
        return "media";
    if (has("/element/") && (ext(".json") || ext(".json5")))
        return "strings/element";
    if (ext(".json") || ext(".json5") || ext(".xml"))
        return "resource-data";
    return "other";
}

bool inspectHapResources(const std::string& path,
                         HapResourceReport& report,
                         std::string& err) {
    report = HapResourceReport{};
    ZipArchive archive;
    if (!archive.open(path, err)) return false;

    for (const auto& entry : archive.entries()) {
        const std::string& name = entry.name;
        if (name == "resources.index" || endsWith(name, "/resources.index")) {
            report.hasResourceIndex = true;
            report.resourceIndexSize = entry.usize;
            std::vector<uint8_t> indexBytes;
            std::string indexReadError;
            if (!archive.read(entry, indexBytes, indexReadError)) {
                report.resourceIndexError = "cannot read resources.index: " + indexReadError;
            } else {
                std::string decodeError;
                report.resourceIndexDecoded = decodeResourceIndex(indexBytes, report.index, decodeError);
                if (!report.resourceIndexDecoded) report.resourceIndexError = decodeError;
            }
            continue;
        }
        if (name.rfind("resources/", 0) != 0 || name.empty() || name.back() == '/')
            continue;

        ResourceFile file;
        file.path = name;
        file.category = resourceCategory(name);
        file.size = entry.usize;
        report.totalBytes += entry.usize;
        report.files.push_back(file);
    }
    return true;
}

}
