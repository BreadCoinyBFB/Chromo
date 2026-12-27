#pragma once
#include <string>
#include <vector>
namespace chromo {
struct RuntimeLocation { bool found = false; std::string path, how; };
// Locates a toolchain executable: $<envVar>, then next to the chromo binary, then PATH.
RuntimeLocation locateTool(const std::string& name, const char* envVar);
// The OpenHarmony ets_runtime VM executable (ark_js_vm); env CHROMO_ARK_VM.
RuntimeLocation locateArkVm();
struct RunResult { bool launched = false; int exitCode = -1; int signal = 0; std::string out, err, error; };
// Runs argv[0] with captured stdout/stderr and a timeout.
RunResult runCommand(const std::vector<std::string>& argv, int timeoutSec);
RunResult runBytecode(const std::string& vmPath, const std::string& abcPath, int timeoutSec);
}
