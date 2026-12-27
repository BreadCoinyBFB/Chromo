#pragma once

#include <cstdint>
#include <vector>

#ifdef CHROMO_HAS_EMBEDDED_ARK
#include "ecmascript/napi/include/jsnapi.h"

namespace chromo {

struct ArkLifecycleInvocationResult {
    bool attempted = false;
    bool returnedValuePresent = false;
    bool exceptionCaught = false;
};

// Invoke an already-resolved callable with an explicit receiver and argument
// list supplied by a real framework adapter. This function deliberately does
// not manufacture AbilityContext objects, WindowStage objects, or other HarmonyOS
// framework values.
ArkLifecycleInvocationResult invokeCallableLifecycle(
    const panda::EcmaVM* vm,
    panda::Local<panda::JSValueRef> callable,
    panda::Local<panda::JSValueRef> receiver,
    const std::vector<panda::Local<panda::JSValueRef>>& arguments);

} // namespace chromo
#endif
