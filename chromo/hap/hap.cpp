#include "chromo/hap.h"
#include "chromo/json5.h"
#include "chromo/zip.h"
namespace chromo {
static bool startsWith(const std::string& s, const char* p) { return s.rfind(p, 0) == 0; }
static bool endsWith(const std::string& s, const char* p) { std::string t(p); return s.size() >= t.size() && s.compare(s.size() - t.size(), t.size(), t) == 0; }

bool inspectHap(const std::string& path, HapReport& r, std::string& err) {
    ZipArchive z;
    if (!z.open(path, err)) return false;
    r.validZip = true; r.model = "unknown";
    for (auto& e : z.entries()) {
        const std::string& n = e.name;
        if (endsWith(n, ".abc")) r.abc.push_back(n);
        else if (endsWith(n, ".so")) r.nativeLibs.push_back(n);
        else if (startsWith(n, "resources/") || n == "resources.index") r.resources.push_back(n);
        if (endsWith(n, ".so") && n.find("arm64-v8a") == std::string::npos)
            r.warnings.push_back("native library for non-arm64 ABI: " + n);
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
        if (auto v = m->get("deviceTypes")) for (auto& d : v->a) r.deviceTypes.push_back(d.str());
        if (auto v = m->get("abilities")) for (auto& a : v->a) if (auto n = a.get("name")) r.abilities.push_back(n->str());
        if (r.model == "stage" && !m->get("abilities") && r.moduleType == "entry")
            r.warnings.push_back("entry module declares no abilities");
        if (m->get("extensionAbilities")) r.unsupported.push_back("ExtensionAbility declared (not supported until later milestones)");
        if (m->get("requestPermissions")) r.warnings.push_back("requestPermissions declared (permission model not implemented)");
    } else if (r.model == "stage") r.warnings.push_back("metadata has no 'module' object");
    if (r.abc.empty()) r.unsupported.push_back("no .abc bytecode in package");
    for (auto& l : r.nativeLibs)
        if (l.find("arm64-v8a") != std::string::npos)
            r.unsupported.push_back("HarmonyOS native library (NAPI/OHOS ABI, needs OHOS libc): " + l);
    return true;
}
}
