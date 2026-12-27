#pragma once
#include <string>
#include <vector>

namespace chromo {
struct ApiModuleInfo {
    std::string name;
    std::string area;
    std::string purpose;
    std::string status;
};

const std::vector<ApiModuleInfo>& harmonyApiModules();
const ApiModuleInfo* findHarmonyApiModule(const std::string& name);
int cmdApiList();
int cmdApiInspect(const std::string& name);
int cmdApiResolve(const std::string& specifier);
int cmdApiScan(const std::string& sourcePath);
int cmdApiCompatibility();
}
