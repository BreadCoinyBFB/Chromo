// The bytecode optimizer's global options object. In OpenHarmony it is defined inside bytecode_optimizer/optimize_bytecode.cpp
// (the optimizer itself), which Chromo does not build (ENABLE_BYTECODE_OPT off). es2abc's option parser still writes to it
// (aot/options.cpp: panda::bytecodeopt::options.SetSkipMethodsWithEh), so the definition is provided here, unchanged.
// See docs/bionic-adaptations.md.
#include "bytecode_optimizer/bytecodeopt_options.h"

namespace panda::bytecodeopt {
Options options("");
}  // namespace panda::bytecodeopt
