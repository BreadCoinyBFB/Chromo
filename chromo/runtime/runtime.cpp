#include "chromo/runtime.h"
#include <cerrno>
#include <csignal>
#include <ctime>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <string>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
namespace chromo {
static bool isExec(const std::string& p) { struct stat st; return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode) && access(p.c_str(), X_OK) == 0; }

RuntimeLocation locateTool(const std::string& name, const char* envVar) {
    RuntimeLocation r;
    if (envVar) if (const char* e = getenv(envVar)) {
        r.how = std::string("$") + envVar;
        if (isExec(e)) r.found = true;
        r.path = e;
        return r;
    }
    char self[4096]; ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1);
    if (n > 0) {
        self[n] = 0; std::string d(self); d = d.substr(0, d.rfind('/'));
        std::string c = d + "/" + name;
        if (isExec(c)) { r.found = true; r.path = c; r.how = "next to chromo binary"; return r; }
    }
    if (const char* path = getenv("PATH")) {
        std::string s(path); size_t i = 0;
        while (i <= s.size()) {
            size_t j = s.find(':', i); if (j == std::string::npos) j = s.size();
            std::string c = s.substr(i, j - i) + "/" + name;
            if (isExec(c)) { r.found = true; r.path = c; r.how = "PATH"; return r; }
            i = j + 1;
        }
    }
    r.how = std::string("not found (") + (envVar ? std::string("$") + envVar + ", " : "") + "chromo bin dir, PATH)";
    return r;
}
RuntimeLocation locateArkVm() { return locateTool("ark_js_vm", "CHROMO_ARK_VM"); }

RunResult runCommand(const std::vector<std::string>& argvIn, int timeoutSec) {
    RunResult r; int po[2], pe[2];
    if (argvIn.empty()) { r.error = "empty command"; return r; }
    if (pipe(po) || pipe(pe)) { r.error = std::string("pipe: ") + strerror(errno); return r; }
    pid_t pid = fork();
    if (pid < 0) { r.error = std::string("fork: ") + strerror(errno); return r; }
    if (pid == 0) {
        dup2(po[1], 1); dup2(pe[1], 2); close(po[0]); close(pe[0]); close(po[1]); close(pe[1]);
        std::vector<char*> av; for (auto& a : argvIn) av.push_back(const_cast<char*>(a.c_str())); av.push_back(nullptr);
        execv(argvIn[0].c_str(), av.data());
        _exit(127);
    }
    close(po[1]); close(pe[1]); r.launched = true;
    int fds[2] = {po[0], pe[0]}; bool open_[2] = {true, true};
    time_t deadline = time(nullptr) + timeoutSec; bool timedOut = false;
    while (open_[0] || open_[1]) {
        if (time(nullptr) >= deadline) { kill(pid, SIGKILL); timedOut = true; break; }
        struct pollfd p[2]; int k = 0; int idx[2];
        for (int i = 0; i < 2; ++i) if (open_[i]) { p[k] = {fds[i], POLLIN, 0}; idx[k++] = i; }
        if (poll(p, k, 200) < 0 && errno != EINTR) break;
        for (int j = 0; j < k; ++j) if (p[j].revents) {
            char buf[4096]; ssize_t n = read(fds[idx[j]], buf, sizeof buf);
            if (n <= 0) open_[idx[j]] = false; else (idx[j] == 0 ? r.out : r.err).append(buf, n);
        }
    }
    close(po[0]); close(pe[0]);
    int st = 0; waitpid(pid, &st, 0);
    if (timedOut) r.error = "timed out after " + std::to_string(timeoutSec) + "s";
    if (WIFEXITED(st)) { r.exitCode = WEXITSTATUS(st); if (r.exitCode == 127 && r.out.empty() && r.err.empty()) r.error = "exec failed (wrong ABI/linker or missing shared libs?)"; }
    else if (WIFSIGNALED(st)) r.signal = WTERMSIG(st);
    return r;
}

RunResult runBytecode(const std::string& vm, const std::string& abc, int timeoutSec) {
    // Extra VM arguments: $CHROMO_ARK_ARGS (space separated) or, by default, the C interpreter: our ark_js_vm is built
    // without the compiler-generated asm-interpreter stubs (see docs/bionic-adaptations.md).
    std::vector<std::string> args{vm};
    const char* ea = getenv("CHROMO_ARK_ARGS");
    std::string extra = ea ? ea : "--asm-interpreter=false";
    for (size_t i = 0; i < extra.size();) {
        while (i < extra.size() && extra[i] == ' ') ++i;
        size_t j = extra.find(' ', i); if (j == std::string::npos) j = extra.size();
        if (j > i) args.push_back(extra.substr(i, j - i));
        i = j;
    }
    args.push_back(abc);
    return runCommand(args, timeoutSec);
}
}
