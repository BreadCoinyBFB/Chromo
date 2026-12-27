// CHROMO DEVIATION (see docs/bionic-adaptations.md): minimal stand-in for OpenHarmony's
// panda::bytecodeopt::BytecodeAnalysisResults / BytecodeAnalysisResult (bytecode_optimizer/bytecode_analysis_results.h).
//
// Why: es2panda/util/helpers.cpp defines Helpers::SetConstantLocalExportSlots UNGUARDED and calls these two members, but
// the real header drags in the compiler's whole IR (compiler/optimizer/ir/graph.h and ~a dozen generated headers).
// Chromo builds es2abc WITHOUT the bytecode optimizer (ENABLE_BYTECODE_OPT / PANDA_WITH_BYTECODE_OPTIMIZER undefined), so the
// only consumer of the stored data would be optimizer code that is not built: the data is written and never read.
// Only the members es2abc actually calls are provided. Replace with the real class once the optimizer is built.
#pragma once
#include <cstdint>
#include <string>
#include <unordered_set>

namespace panda::bytecodeopt {
class BytecodeAnalysisResult {
public:
    void SetConstantLocalExportSlots(const std::unordered_set<uint32_t> &slots) { constantLocalExportSlots_ = slots; }
    const std::unordered_set<uint32_t> &GetConstantLocalExportSlots() const { return constantLocalExportSlots_; }

private:
    std::unordered_set<uint32_t> constantLocalExportSlots_;
};

class BytecodeAnalysisResults {
public:
    static BytecodeAnalysisResult &GetOrCreateBytecodeAnalysisResult(const std::string &recordName, bool &exists);
};
}  // namespace panda::bytecodeopt
