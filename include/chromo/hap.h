#pragma once
#include <string>
#include <vector>
namespace chromo {
struct HapReport {
    bool validZip = false;
    std::string model;            // "stage", "fa", "unknown"
    std::string metadataFile;     // module.json / module.json5 / config.json
    std::string bundleName, versionName, moduleName, moduleType, mainElement;
    std::vector<std::string> deviceTypes, abilities, abc, nativeLibs, resources;
    std::vector<std::string> unsupported;
    std::vector<std::string> warnings;
};
bool inspectHap(const std::string& path, HapReport& r, std::string& err);
}
