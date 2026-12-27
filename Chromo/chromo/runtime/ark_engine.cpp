#include "chromo/ark_engine.h"

#include "chromo/abc.h"
#include "chromo/runtime.h"
#include "core/elfcheck.h"

#include <cstdio>
#include <string>

namespace chromo {

const char* arkEngineStateName(ArkEngineState state) {
    switch (state) {
        case ArkEngineState::Unavailable: return "UNAVAILABLE";
        case ArkEngineState::Ready: return "READY";
        case ArkEngineState::Executing: return "EXECUTING";
        case ArkEngineState::Completed: return "COMPLETED";
        case ArkEngineState::Failed: return "FAILED";
    }
    return "UNKNOWN";
}

const char* arkEngineErrorName(ArkEngineError error) {
    switch (error) {
        case ArkEngineError::None: return "NONE";
        case ArkEngineError::RuntimeNotFound: return "RUNTIME_NOT_FOUND";
        case ArkEngineError::InvalidRuntime: return "INVALID_RUNTIME";
        case ArkEngineError::InvalidAbc: return "INVALID_ABC";
        case ArkEngineError::LaunchFailure: return "LAUNCH_FAILURE";
        case ArkEngineError::Timeout: return "TIMEOUT";
        case ArkEngineError::RuntimeSignal: return "RUNTIME_SIGNAL";
        case ArkEngineError::RuntimeExit: return "RUNTIME_EXIT";
    }
    return "UNKNOWN";
}

ArkEngineInfo ArkEngineHost::inspect() const {
    ArkEngineInfo info;
    const RuntimeLocation location = locateArkVm();
    info.discovery = location.how;
    if (!location.found) {
        info.error = location.how;
        return info;
    }
    info.path = location.path;

    const ElfInfo elf = readElf(location.path);
    if (!elf.ok || !elf.is64 || elf.machine != 183) {
        info.error = elf.ok ? "ark_js_vm must be a 64-bit AArch64 ELF" : elf.err;
        return info;
    }
    const bool staticOrBionic = elf.interp.empty() ||
        elf.interp.find("linker64") != std::string::npos ||
        elf.interp.find("/system/bin") != std::string::npos;
    if (!staticOrBionic) {
        info.error = "ark_js_vm uses a non-Bionic ELF interpreter: " + elf.interp;
        return info;
    }
    info.path = location.path;
    info.aarch64 = true;
    info.bionic = !elf.interp.empty();
    info.state = ArkEngineState::Ready;
    return info;
}

ArkEngineExecution ArkEngineHost::executeAbc(const std::string& abcPath, int timeoutSeconds) const {
    ArkEngineExecution result;
    AbcHeader header;
    std::string error;
    if (!readAbcHeader(abcPath, header, error)) {
        result.error = ArkEngineError::InvalidAbc;
        result.message = error;
        return result;
    }

    const ArkEngineInfo info = inspect();
    if (info.state != ArkEngineState::Ready) {
        result.error = info.path.empty() && (info.discovery.find("not found") != std::string::npos ||
            info.discovery.find("CHROMO_ARK_VM") != std::string::npos ||
            info.discovery.find("chromo bin dir") != std::string::npos)
            ? ArkEngineError::RuntimeNotFound : ArkEngineError::InvalidRuntime;
        result.message = info.error.empty() ? info.discovery : info.error;
        result.state = ArkEngineState::Unavailable;
        return result;
    }

    result.state = ArkEngineState::Executing;
    const RunResult run = runBytecode(info.path, abcPath, timeoutSeconds);
    result.output = run.out;
    result.diagnostics = run.err;
    result.exitCode = run.exitCode;
    result.signal = run.signal;
    if (!run.launched || !run.error.empty()) {
        result.error = run.error.find("timed out") != std::string::npos
            ? ArkEngineError::Timeout : ArkEngineError::LaunchFailure;
        result.message = run.error;
    } else if (run.signal != 0) {
        result.error = ArkEngineError::RuntimeSignal;
        result.message = "Ark runtime terminated by signal " + std::to_string(run.signal);
    } else if (run.exitCode != 0) {
        result.error = ArkEngineError::RuntimeExit;
        result.message = "Ark runtime exited with status " + std::to_string(run.exitCode);
    } else {
        result.ok = true;
        result.state = ArkEngineState::Completed;
        result.error = ArkEngineError::None;
        result.message = "Ark runtime completed ABC execution";
    }
    if (!result.ok) result.state = ArkEngineState::Failed;
    return result;
}

int cmdArkEngineInspect() {
    const ArkEngineInfo info = ArkEngineHost{}.inspect();
    std::printf("Chromo Ark Engine Host (M14.7)\n");
    std::printf("State          : %s\n", arkEngineStateName(info.state));
    std::printf("Discovery      : %s\n", info.discovery.c_str());
    if (info.state != ArkEngineState::Ready) {
        std::printf("Runtime        : unavailable\nReason         : %s\n", info.error.c_str());
        std::printf("Execution      : NOT AVAILABLE (no substitute VM is used)\n");
        return 4;
    }
    std::printf("Runtime        : %s\n", info.path.c_str());
    std::printf("Architecture   : %s\n", info.aarch64 ? "AArch64" : "unknown");
    std::printf("ABI            : %s\n", info.bionic ? "Android Bionic" : "static ELF");
    std::printf("Engine         : OpenHarmony ark_js_vm (external process host)\n");
    std::printf("Execution      : READY; actual ABC execution uses the OpenHarmony engine\n");
    return 0;
}

int cmdArkEngineRun(const char* abcPath) {
    const ArkEngineExecution result = ArkEngineHost{}.executeAbc(abcPath);
    if (!result.output.empty()) std::fwrite(result.output.data(), 1, result.output.size(), stdout);
    if (!result.diagnostics.empty()) std::fwrite(result.diagnostics.data(), 1, result.diagnostics.size(), stderr);
    if (!result.ok) {
        std::fprintf(stderr, "chromo: M14.7 Ark execution failed [%s]: %s\n",
                     arkEngineErrorName(result.error), result.message.c_str());
        return result.error == ArkEngineError::RuntimeNotFound || result.error == ArkEngineError::InvalidRuntime ? 4 :
               result.error == ArkEngineError::InvalidAbc ? 1 :
               result.error == ArkEngineError::Timeout ? 5 : 6;
    }
    std::fprintf(stderr, "chromo: M14.7 Ark execution state=%s; exit=%d\n",
                 arkEngineStateName(result.state), result.exitCode);
    return 0;
}

} // namespace chromo
