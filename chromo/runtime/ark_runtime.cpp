#include "chromo/ark_runtime.h"

#include <cstdio>

namespace chromo {
namespace {
ArkRuntimeResult success(const char* message) {
    return {true, ArkRuntimeError::None, message};
}
ArkRuntimeResult failure(ArkRuntimeError error, const std::string& message) {
    return {false, error, message};
}
}

const char* arkRuntimeStateName(ArkRuntimeState state) {
    switch (state) {
        case ArkRuntimeState::Created: return "CREATED";
        case ArkRuntimeState::Initialized: return "INITIALIZED";
        case ArkRuntimeState::Running: return "RUNNING";
        case ArkRuntimeState::Stopped: return "STOPPED";
        case ArkRuntimeState::Failed: return "FAILED";
    }
    return "UNKNOWN";
}

const char* arkContextStateName(ArkContextState state) {
    switch (state) {
        case ArkContextState::Ready: return "READY";
        case ArkContextState::Running: return "RUNNING";
        case ArkContextState::Completed: return "COMPLETED";
        case ArkContextState::Failed: return "FAILED";
    }
    return "UNKNOWN";
}

const char* arkRuntimeErrorName(ArkRuntimeError error) {
    switch (error) {
        case ArkRuntimeError::None: return "NONE";
        case ArkRuntimeError::InvalidConfiguration: return "INVALID_CONFIGURATION";
        case ArkRuntimeError::InvalidState: return "INVALID_STATE";
        case ArkRuntimeError::ResourceLimit: return "RESOURCE_LIMIT";
        case ArkRuntimeError::UnsupportedOperation: return "UNSUPPORTED_OPERATION";
    }
    return "UNKNOWN";
}

ArkRuntime::ArkRuntime(const ArkRuntimeConfig& config) : config_(config) {}

ArkRuntimeResult ArkRuntime::initialize() {
    if (state_ != ArkRuntimeState::Created)
        return failure(ArkRuntimeError::InvalidState, "runtime can only initialize from CREATED state");
    if (config_.maxExecutionSteps == 0 || config_.maxCallDepth == 0 ||
        config_.maxRegistersPerFrame == 0 || config_.maxHeapBytes == 0) {
        lastError_ = "all runtime resource limits must be greater than zero";
        state_ = ArkRuntimeState::Failed;
        return failure(ArkRuntimeError::InvalidConfiguration, lastError_);
    }
    state_ = ArkRuntimeState::Initialized;
    lastError_.clear();
    return success("runtime initialized; execution engine is not part of M7.1");
}

ArkRuntimeResult ArkRuntime::createContext(uint32_t methodOffset, uint32_t registerCount,
                                           ArkExecutionContext& out) {
    if (state_ != ArkRuntimeState::Initialized)
        return failure(ArkRuntimeError::InvalidState, "execution contexts require an INITIALIZED runtime");
    if (registerCount > config_.maxRegistersPerFrame)
        return failure(ArkRuntimeError::ResourceLimit, "requested register count exceeds maxRegistersPerFrame");
    if (nextContextId_ == 0)
        return failure(ArkRuntimeError::ResourceLimit, "execution context identifier space exhausted");
    out = ArkExecutionContext{};
    out.id = nextContextId_++;
    out.methodOffset = methodOffset;
    out.registerCount = registerCount;
    out.state = ArkContextState::Ready;
    ++contextCount_;
    return success("execution context created in READY state; no bytecode was executed");
}

ArkRuntimeResult ArkRuntime::shutdown() {
    if (state_ != ArkRuntimeState::Initialized && state_ != ArkRuntimeState::Stopped)
        return failure(ArkRuntimeError::InvalidState, "runtime can only shut down from INITIALIZED state");
    state_ = ArkRuntimeState::Stopped;
    return success("runtime stopped");
}

ArkRuntimeResult ArkRuntime::markFailed(const std::string& reason) {
    if (state_ == ArkRuntimeState::Stopped)
        return failure(ArkRuntimeError::InvalidState, "a stopped runtime cannot transition to FAILED");
    state_ = ArkRuntimeState::Failed;
    lastError_ = reason.empty() ? "unspecified runtime failure" : reason;
    return success("runtime marked FAILED");
}

int cmdArkRuntimeInspect() {
    const ArkRuntimeConfig config;
    std::printf("Chromo Ark Runtime Architecture (M7.1)\n");
    std::printf("Runtime state             : %s (initial state)\n", arkRuntimeStateName(ArkRuntimeState::Created));
    std::printf("Execution context states  : READY / RUNNING / COMPLETED / FAILED\n");
    std::printf("Error categories          : NONE / INVALID_CONFIGURATION / INVALID_STATE / RESOURCE_LIMIT / UNSUPPORTED_OPERATION\n");
    std::printf("Max execution steps       : %llu (configured default; not enforced in M7.1)\n", static_cast<unsigned long long>(config.maxExecutionSteps));
    std::printf("Max call depth            : %u (configured default; not enforced in M7.1)\n", config.maxCallDepth);
    std::printf("Max registers per frame   : %u (context allocation guard)\n", config.maxRegistersPerFrame);
    std::printf("Max heap bytes            : %llu (configured default; heap not implemented)\n", static_cast<unsigned long long>(config.maxHeapBytes));
    std::printf("ABC validation required   : %s (policy flag; pipeline not connected)\n", config.requireAbcValidation ? "yes" : "no");
    std::printf("Bytecode decoder          : NOT IMPLEMENTED (M7.3)\n");
    std::printf("VM core                  : IMPLEMENTED (M7.5 lifecycle and frame substrate)\nOpcode execution          : PARTIAL (M7.6 primitive subset; M7.7 control flow)\n");
    std::printf("ABC/HAP execution         : NOT ESTABLISHED\n");
    return 0;
}

int cmdArkRuntimeDemo() {
    ArkRuntime runtime;
    std::printf("Chromo Ark Runtime Architecture Demo (M7.1)\n");
    std::printf("  initial state : %s\n", arkRuntimeStateName(runtime.state()));
    ArkRuntimeResult init = runtime.initialize();
    if (!init.ok) {
        std::printf("  initialize    : FAIL (%s: %s)\n", arkRuntimeErrorName(init.error), init.message.c_str());
        return 1;
    }
    std::printf("  initialize    : PASS (%s)\n", arkRuntimeStateName(runtime.state()));
    ArkExecutionContext context;
    ArkRuntimeResult created = runtime.createContext(0, 4, context);
    if (!created.ok) {
        std::printf("  context       : FAIL (%s: %s)\n", arkRuntimeErrorName(created.error), created.message.c_str());
        return 1;
    }
    std::printf("  context       : PASS (id=%llu, method-offset=%u, registers=%u, state=%s)\n",
                static_cast<unsigned long long>(context.id), context.methodOffset,
                context.registerCount, arkContextStateName(context.state));
    std::printf("  contexts      : %zu\n", runtime.contextCount());
    ArkRuntimeResult stopped = runtime.shutdown();
    if (!stopped.ok) {
        std::printf("  shutdown      : FAIL (%s)\n", stopped.message.c_str());
        return 1;
    }
    std::printf("  shutdown      : PASS (%s)\n", arkRuntimeStateName(runtime.state()));
    std::printf("  bytecode      : NOT EXECUTED (M7.1 architecture only)\n");
    return 0;
}

} // namespace chromo
