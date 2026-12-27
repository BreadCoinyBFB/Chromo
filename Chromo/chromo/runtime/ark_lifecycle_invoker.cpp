#include "chromo/ark_lifecycle_invoker.h"

#ifdef CHROMO_HAS_EMBEDDED_ARK
#include <climits>

namespace chromo {

ArkLifecycleInvocationResult invokeCallableLifecycle(
    const panda::EcmaVM* vm,
    panda::Local<panda::JSValueRef> callable,
    panda::Local<panda::JSValueRef> receiver,
    const std::vector<panda::Local<panda::JSValueRef>>& arguments)
{
    ArkLifecycleInvocationResult result;
    if (vm == nullptr || callable.IsEmpty() || !callable->IsFunction(vm) ||
        arguments.size() > static_cast<size_t>(INT_MAX)) {
        return result;
    }

    // FunctionRef::Call receives the receiver and arguments from the caller;
    // no guessed callback ABI or synthetic framework objects are introduced.
    panda::Local<panda::FunctionRef> function = callable;
    panda::TryCatch tryCatch(vm);
    result.attempted = true;
    panda::Local<panda::JSValueRef> returned = function->Call(
        vm, receiver, arguments.empty() ? nullptr : arguments.data(),
        static_cast<int32_t>(arguments.size()));
    result.exceptionCaught = tryCatch.HasCaught();
    result.returnedValuePresent = !returned.IsEmpty() && !result.exceptionCaught;
    if (result.exceptionCaught) {
        (void)tryCatch.GetAndClearException();
    }
    return result;
}

} // namespace chromo
#endif
