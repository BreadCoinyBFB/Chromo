#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace chromo {

enum class ArkRuntimeState {
    Created,
    Initialized,
    Running,
    Stopped,
    Failed
};

enum class ArkContextState {
    Ready,
    Running,
    Completed,
    Failed
};

enum class ArkRuntimeError {
    None,
    InvalidConfiguration,
    InvalidState,
    ResourceLimit,
    UnsupportedOperation
};

struct ArkRuntimeConfig {
    uint64_t maxExecutionSteps = 1000000;
    uint32_t maxCallDepth = 256;
    uint32_t maxRegistersPerFrame = 65536;
    uint64_t maxHeapBytes = 64ull * 1024ull * 1024ull;
    bool requireAbcValidation = true;
};

struct ArkExecutionContext {
    uint64_t id = 0;
    uint32_t methodOffset = 0;
    uint32_t registerCount = 0;
    uint32_t programCounter = 0;
    ArkContextState state = ArkContextState::Ready;
};

struct ArkRuntimeResult {
    bool ok = false;
    ArkRuntimeError error = ArkRuntimeError::None;
    std::string message;
};

class ArkRuntime {
public:
    explicit ArkRuntime(const ArkRuntimeConfig& config = ArkRuntimeConfig{});
    ArkRuntimeResult initialize();
    ArkRuntimeResult createContext(uint32_t methodOffset, uint32_t registerCount,
                                   ArkExecutionContext& out);
    ArkRuntimeResult shutdown();
    ArkRuntimeResult markFailed(const std::string& reason);

    ArkRuntimeState state() const { return state_; }
    const ArkRuntimeConfig& config() const { return config_; }
    size_t contextCount() const { return contextCount_; }
    const std::string& lastError() const { return lastError_; }

private:
    ArkRuntimeConfig config_;
    ArkRuntimeState state_ = ArkRuntimeState::Created;
    size_t contextCount_ = 0;
    uint64_t nextContextId_ = 1;
    std::string lastError_;
};

const char* arkRuntimeStateName(ArkRuntimeState state);
const char* arkContextStateName(ArkContextState state);
const char* arkRuntimeErrorName(ArkRuntimeError error);
int cmdArkRuntimeInspect();
int cmdArkRuntimeDemo();

} // namespace chromo
