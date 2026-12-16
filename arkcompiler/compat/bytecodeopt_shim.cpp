// CHROMO DEVIATION: see bytecodeopt_shim.h.
#include "bytecodeopt_shim.h"

#include <map>
#include <mutex>

namespace panda::bytecodeopt {
BytecodeAnalysisResult &BytecodeAnalysisResults::GetOrCreateBytecodeAnalysisResult(const std::string &recordName, bool &exists)
{
    static std::mutex mutex;
    static std::map<std::string, BytecodeAnalysisResult> results;  // std::map: references stay valid across inserts
    std::lock_guard<std::mutex> lock(mutex);
    auto it = results.find(recordName);
    exists = it != results.end();
    if (!exists) {
        it = results.emplace(recordName, BytecodeAnalysisResult()).first;
    }
    return it->second;
}
}  // namespace panda::bytecodeopt
