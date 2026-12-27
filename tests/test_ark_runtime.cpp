#include "chromo/ark_runtime.h"
#include <cassert>
#include <cstdint>

int main() {
    using namespace chromo;

    ArkRuntime runtime;
    assert(runtime.state() == ArkRuntimeState::Created);
    assert(runtime.initialize().ok);
    assert(runtime.state() == ArkRuntimeState::Initialized);

    ArkExecutionContext context;
    assert(runtime.createContext(0x120, 8, context).ok);
    assert(context.id == 1);
    assert(context.methodOffset == 0x120);
    assert(context.registerCount == 8);
    assert(context.state == ArkContextState::Ready);
    assert(runtime.contextCount() == 1);

    ArkExecutionContext rejected;
    assert(runtime.createContext(0, 65537, rejected).error == ArkRuntimeError::ResourceLimit);
    assert(runtime.contextCount() == 1);
    assert(runtime.shutdown().ok);
    assert(runtime.state() == ArkRuntimeState::Stopped);
    assert(runtime.createContext(0, 1, rejected).error == ArkRuntimeError::InvalidState);

    ArkRuntimeConfig invalidConfig;
    invalidConfig.maxCallDepth = 0;
    ArkRuntime invalid(invalidConfig);
    ArkRuntimeResult bad = invalid.initialize();
    assert(!bad.ok);
    assert(bad.error == ArkRuntimeError::InvalidConfiguration);
    assert(invalid.state() == ArkRuntimeState::Failed);

    ArkRuntime failed;
    assert(failed.markFailed("test failure").ok);
    assert(failed.state() == ArkRuntimeState::Failed);
    assert(failed.lastError() == "test failure");
    return 0;
}
