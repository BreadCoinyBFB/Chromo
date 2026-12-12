#pragma once
#include <string>
namespace chromo {
struct RuntimeLocation { bool found = false; std::string path, how; };
// Locates the OpenHarmony ets_runtime VM executable (ark_js_vm): $CHROMO_ARK_VM,
// then <prefix>/bin/ark_js_vm next to chromo, then PATH.
RuntimeLocation locateArkVm();
struct RunResult { bool launched = false; int exitCode = -1; int signal = 0; std::string out, err, error; };
RunResult runBytecode(const std::string& vmPath, const std::string& abcPath, int timeoutSec);
}
