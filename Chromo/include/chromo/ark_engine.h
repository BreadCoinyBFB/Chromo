#pragma once

#include <string>

namespace chromo {

enum class ArkEngineState { Unavailable, Ready, Executing, Completed, Failed };
enum class ArkEngineError { None, RuntimeNotFound, InvalidRuntime, InvalidAbc, LaunchFailure, Timeout, RuntimeSignal, RuntimeExit };

struct ArkEngineInfo {
    ArkEngineState state = ArkEngineState::Unavailable;
    std::string path;
    std::string discovery;
    std::string error;
    bool aarch64 = false;
    bool bionic = false;
};

struct ArkEngineExecution {
    bool ok = false;
    ArkEngineState state = ArkEngineState::Failed;
    ArkEngineError error = ArkEngineError::None;
    int exitCode = -1;
    int signal = 0;
    std::string output;
    std::string diagnostics;
    std::string message;
};

class ArkEngineHost {
public:
    ArkEngineInfo inspect() const;
    ArkEngineExecution executeAbc(const std::string& abcPath, int timeoutSeconds = 60) const;
};

const char* arkEngineStateName(ArkEngineState state);
const char* arkEngineErrorName(ArkEngineError error);
int cmdArkEngineInspect();
int cmdArkEngineRun(const char* abcPath);

} // namespace chromo
