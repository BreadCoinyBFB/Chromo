#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "chromo/resource_index.h"
namespace chromo {
struct AbcInfo {
    std::string path;
    bool valid = false;
    std::string version;
    uint32_t fileSize = 0;
    std::string error;
};
struct NativeLibraryInfo {
    std::string path;
    bool validElf = false;
    std::string architecture = "unknown";
    std::vector<std::string> needed;
    std::vector<std::string> ohosSystemNeeded;
    std::string error;
};
struct ResourceFile {
    std::string path;
    std::string category;
    uint32_t size = 0;
};

struct HapResourceReport {
    std::vector<ResourceFile> files;
    bool hasResourceIndex = false;
    uint32_t resourceIndexSize = 0;
    uint64_t totalBytes = 0;
    bool resourceIndexDecoded = false;
    std::string resourceIndexError;
    ResourceIndexReport index;
};

bool inspectHapResources(const std::string& path,
                         HapResourceReport& report,
                         std::string& err);

struct StageAbility {
    std::string name;
    std::string srcEntry;
    std::string type;
};

struct HapReport {
    bool validZip = false;
    std::string model;
    std::string metadataFile;
    std::string bundleName, versionName, moduleName, moduleType, mainElement;
    std::string compileMode, entryAbility, entrySrcEntry;
    std::vector<std::string> deviceTypes, abilities, abc, nativeLibs, resources;
    std::vector<StageAbility> abilityEntries;
    std::vector<AbcInfo> abcInfo;
    std::vector<NativeLibraryInfo> nativeInfo;
    std::vector<std::string> unsupported;
    std::vector<std::string> warnings;
};
bool inspectHap(const std::string& path, HapReport& r, std::string& err);

// M2.1: validated, in-memory description of a HAP package. This does not
// extract files or start an Ability; it establishes a safe package boundary.
struct StageResolution {
    bool applicable = false;
    bool resolved = false;
    std::string moduleType;
    std::string compileMode;
    std::string mainElement;
    std::string mainAbility;
    std::string declaredSourceEntry;
    std::string normalizedSourceEntry;
    bool sourceMemberPresent = false;
    std::vector<StageAbility> abilities;
    std::vector<std::string> warnings;
};

// M2.3: inventory and conservative role mapping for packaged Ark bytecode.
// This is package-level discovery, not Panda/ABC method or symbol resolution.
struct AbcModuleRecord {
    std::string path;
    std::string logicalName;
    std::string role;
    std::string version;
    uint32_t fileSize = 0;
    bool valid = false;
    bool entryCandidate = false;
    std::string mappingStatus;
    std::string note;
};

// M2.5: package-local native library registry. Dependency classification is
// metadata only; Chromo does not dlopen packaged libraries at this stage.
struct NativeDependencyRecord {
    std::string name;
    std::string resolution; // packaged, OpenHarmony system, platform system, unresolved
};
struct NativeLibraryRecord {
    std::string path;
    std::string fileName;
    bool validElf = false;
    std::string architecture;
    bool architectureMatchesAbi = false;
    std::string abiDirectory;
    std::vector<NativeDependencyRecord> dependencies;
    std::string error;
};
struct NativeLibraryRegistry {
    std::vector<NativeLibraryRecord> libraries;
    uint32_t packagedDependencies = 0;
    uint32_t openHarmonyDependencies = 0;
    uint32_t platformDependencies = 0;
    uint32_t unresolvedDependencies = 0;
    uint32_t architectureMismatches = 0;
};

// M2.6: assembled application context and non-executing launch plan.
struct ApplicationInitialization {
    bool attempted = false;
    bool initialized = false;
    bool hasWarnings = false;
    std::string state = "not initialized";
    std::string bundleName;
    std::string moduleName;
    std::string mainAbility;
    std::string compileMode;
    std::vector<std::string> boundAbcCandidates;
    bool resourcesAttached = false;
    bool nativePreflightPassed = false;
    std::vector<std::string> warnings;
    std::vector<std::string> blockers;
};

struct HapPackage {
    std::string path;
    HapReport inspection;
    std::vector<std::string> members;
    uint64_t fileCount = 0;
    uint64_t totalUncompressedBytes = 0;
    uint64_t abcCount = 0;
    uint64_t nativeLibraryCount = 0;
    uint64_t resourceCount = 0;
    StageResolution stage;
    std::vector<AbcModuleRecord> abcModules;
    // M2.4: decoded resource index and packaged resource inventory attached
    // to the loaded package. A missing/invalid index is reported, not fatal.
    HapResourceReport resourceReport;
    NativeLibraryRegistry nativeRegistry;
    ApplicationInitialization application;

};

bool loadHapPackage(const std::string& path, HapPackage& package,
                    std::string& err);
bool resolveStageMetadata(HapPackage& package, std::string& err);
bool initializeApplication(HapPackage& package, std::string& err);
}
