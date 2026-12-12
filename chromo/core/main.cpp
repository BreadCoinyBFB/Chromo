#include "chromo/abc.h"
#include "chromo/hap.h"
#include "chromo/runtime.h"
#include "diagnostics/log.h"
#include "elfcheck.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/utsname.h>
#include <sys/stat.h>
#include <unistd.h>

#define CHROMO_VERSION "0.1.0-m1"
using namespace chromo;

static bool exists(const std::string& p) { struct stat st; return stat(p.c_str(), &st) == 0; }

static void join(const char* label, const std::vector<std::string>& v) {
    std::printf("%s", label);
    if (v.empty()) std::printf(" (none)");
    for (auto& s : v) std::printf("\n    %s", s.c_str());
    std::printf("\n");
}

static int cmdVersion() {
    std::printf("chromo %s\n", CHROMO_VERSION);
    return 0;
}

// Returns 0 ok, 1 usable-with-warnings, 2 blocking problem for the VM.
static int vmChecks(const RuntimeLocation& loc, bool verbose) {
    if (getenv("CHROMO_SKIP_ELF_CHECK")) return 0;  // test hook only: exercises the process bridge with stand-in executables
    if (!loc.found) { if (verbose) std::printf("  [FAIL] ark_js_vm: %s\n", loc.how.c_str()); return 2; }
    ElfInfo e = readElf(loc.path);
    if (!e.ok) { std::printf("  [FAIL] %s: %s\n", loc.path.c_str(), e.err.c_str()); return 2; }
    int rc = 0;
    if (e.machine != 183) { std::printf("  [FAIL] ark_js_vm machine=%u, expected 183 (AArch64)\n", e.machine); rc = 2; }
    else if (verbose) std::printf("  [ OK ] ark_js_vm is AArch64 ELF (%s)\n", loc.path.c_str());
    if (e.interp.find("linker64") == std::string::npos && e.interp.find("/system/bin") == std::string::npos && !e.interp.empty()) {
        std::printf("  [FAIL] ELF interpreter is '%s' (glibc/desktop Linux?); needs Bionic (/system/bin/linker64)\n", e.interp.c_str()); rc = 2;
    } else if (verbose) std::printf("  [ OK ] ELF interpreter: %s\n", e.interp.empty() ? "(static/none)" : e.interp.c_str());
    return rc;
}

static int cmdRuntimeInfo() {
    struct utsname u; uname(&u);
    std::printf("Chromo        : %s\n", CHROMO_VERSION);
#ifdef __BIONIC__
    std::printf("Host libc     : Bionic\n");
#else
    std::printf("Host libc     : non-Bionic (glibc/musl) -- not the Termux target\n");
#endif
    std::printf("Host machine  : %s (%s %s)\n", u.machine, u.sysname, u.release);
    RuntimeLocation loc = locateArkVm();
    std::printf("Ark VM        : %s\n", loc.found ? loc.path.c_str() : "NOT FOUND");
    std::printf("  lookup      : %s\n", loc.how.c_str());
    if (loc.found) {
        vmChecks(loc, true);
        std::printf("  source pin  : see arkcompiler/PINNED_REVISION (build-time record)\n");
    }
    std::printf("Supported ABC : unknown -- Chromo does not guess; the VM is the authority.\n"
                "                Compile test.abc with the es2abc from the SAME OpenHarmony revision.\n");
    return loc.found ? 0 : 1;
}

static int cmdDoctor() {
    int bad = 0, warn = 0;
    std::printf("chromo doctor\n");
    struct utsname u; uname(&u);
    bool arm = !std::strcmp(u.machine, "aarch64") || !std::strcmp(u.machine, "arm64");
    std::printf("  [%s] CPU architecture: %s\n", arm ? " OK " : "FAIL", u.machine); if (!arm) ++bad;
    const char* prefix = getenv("PREFIX");
    bool termux = prefix && std::string(prefix).find("com.termux") != std::string::npos;
    std::printf("  [%s] Termux environment (PREFIX=%s)\n", termux ? " OK " : "WARN", prefix ? prefix : "unset"); if (!termux) ++warn;
#ifdef __BIONIC__
    std::printf("  [ OK ] built against Bionic libc\n");
#else
    std::printf("  [WARN] built against non-Bionic libc\n"); ++warn;
#endif
    std::string pre = prefix ? prefix : "/data/data/com.termux/files/usr";
    const char* icu[] = {"libicuuc.so", "libicui18n.so", "libicudata.so"};
    for (auto l : icu) {
        bool ok = exists(pre + "/lib/" + l);
        std::printf("  [%s] ICU: %s/lib/%s\n", ok ? " OK " : "WARN", pre.c_str(), l); if (!ok) ++warn;
    }
    RuntimeLocation loc = locateArkVm();
    int vr = vmChecks(loc, true);
    if (vr == 2) ++bad;
    std::printf("\nResult: %d blocking problem(s), %d warning(s)\n", bad, warn);
    if (!loc.found) std::printf("Hint: build ark_js_vm (see docs/dependency-report.md) and set CHROMO_ARK_VM=/path/to/ark_js_vm\n");
    return bad ? 1 : 0;
}

static int cmdInspect(const char* path) {
    HapReport r; std::string err;
    if (!inspectHap(path, r, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::printf("Package      : %s\nZIP valid    : yes\nApp model    : %s\nMetadata     : %s\n",
                path, r.model.c_str(), r.metadataFile.empty() ? "(missing)" : r.metadataFile.c_str());
    std::printf("Bundle       : %s %s\nModule       : %s (%s)\nMain element : %s\n",
                r.bundleName.c_str(), r.versionName.c_str(), r.moduleName.c_str(), r.moduleType.c_str(), r.mainElement.c_str());
    join("Device types :", r.deviceTypes); join("Abilities    :", r.abilities);
    join("Bytecode .abc:", r.abc); join("Native libs   :", r.nativeLibs);
    std::printf("Resources    : %zu file(s)\n", r.resources.size());
    if (!r.warnings.empty()) join("Warnings     :", r.warnings);
    if (!r.unsupported.empty()) join("UNSUPPORTED  :", r.unsupported);
    else std::printf("Unsupported  : none detected\n");
    return r.unsupported.empty() ? 0 : 3;
}

static int cmdRunBytecode(const char* path) {
    AbcHeader h; std::string err;
    if (!readAbcHeader(path, h, err)) { CHROMO_ERR("%s: %s", path, err.c_str()); return 1; }
    std::fprintf(stderr, "chromo: abc version %s, %u bytes, checksum 0x%08x\n", abcVersionString(h).c_str(), h.fileSize, h.checksum);
    RuntimeLocation loc = locateArkVm();
    if (!loc.found) { CHROMO_ERR("Ark runtime (ark_js_vm) not found: %s", loc.how.c_str()); return 4; }
    if (vmChecks(loc, false) == 2) { CHROMO_ERR("Ark runtime binary is not runnable on this host (see 'chromo doctor')"); return 4; }
    RunResult r = runBytecode(loc.path, path, 60);
    std::fwrite(r.out.data(), 1, r.out.size(), stdout);
    std::fwrite(r.err.data(), 1, r.err.size(), stderr);
    if (!r.launched || !r.error.empty()) { CHROMO_ERR("%s", r.error.c_str()); if (!r.launched) return 4; }
    if (r.signal) { CHROMO_ERR("runtime killed by signal %d", r.signal); return 5; }
    if (r.exitCode != 0) {
        CHROMO_ERR("runtime exited with status %d (bytecode version %s may be incompatible with this runtime)", r.exitCode, abcVersionString(h).c_str());
        return 6;
    }
    std::fprintf(stderr, "chromo: runtime exit status 0\n");
    return 0;
}

static int notYet(const char* what, const char* ms) {
    CHROMO_ERR("'%s' is not implemented in M1 (planned: %s)", what, ms);
    return 2;
}

static void usage() {
    std::fprintf(stderr, "usage: chromo --version | doctor | runtime-info | inspect <app.hap> | run-bytecode <file.abc>\n"
                         "       chromo run <app.hap> (M6) | vnc start|stop (M5)\n");
}

int main(int argc, char** argv) {
    if (argc < 2) { usage(); return 64; }
    std::string c = argv[1];
    if (c == "--version" || c == "-V") return cmdVersion();
    if (c == "doctor") return cmdDoctor();
    if (c == "runtime-info") return cmdRuntimeInfo();
    if (c == "inspect" && argc == 3) return cmdInspect(argv[2]);
    if (c == "run-bytecode" && argc == 3) return cmdRunBytecode(argv[2]);
    if (c == "run") return notYet("run", "M6");
    if (c == "vnc") return notYet("vnc", "M5");
    usage(); return 64;
}
