#include "chromo/window_api.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace chromo {
namespace {
enum class WindowState { Created, Shown, Hidden, Destroyed };
const char* stateName(WindowState state) {
    switch (state) {
        case WindowState::Created: return "CREATED";
        case WindowState::Shown: return "SHOWN";
        case WindowState::Hidden: return "HIDDEN";
        case WindowState::Destroyed: return "DESTROYED";
    }
    return "UNKNOWN";
}
bool parseDimension(const std::string& text, unsigned& value) {
    if (text.empty() || text[0] == '-') return false;
    errno = 0;
    char* end = nullptr;
    unsigned long parsed = std::strtoul(text.c_str(), &end, 10);
    if (errno || end == text.c_str() || !end || *end || parsed < 1 || parsed > 16384) return false;
    value = static_cast<unsigned>(parsed);
    return true;
}
bool safeName(const std::string& name) {
    return !name.empty() && name.size() <= 128 && name.find_first_of("\r\n\t") == std::string::npos;
}
class WindowContext {
public:
    WindowContext(std::string name, unsigned width, unsigned height)
        : name_(std::move(name)), width_(width), height_(height) {}
    bool show() {
        if (state_ != WindowState::Created && state_ != WindowState::Hidden) return false;
        state_ = WindowState::Shown; return true;
    }
    bool hide() {
        if (state_ != WindowState::Shown) return false;
        state_ = WindowState::Hidden; return true;
    }
    bool resize(unsigned width, unsigned height) {
        if (state_ == WindowState::Destroyed || width < 1 || height < 1 || width > 16384 || height > 16384) return false;
        width_ = width; height_ = height; return true;
    }
    bool destroy() {
        if (state_ == WindowState::Destroyed) return false;
        state_ = WindowState::Destroyed; return true;
    }
    WindowState state() const { return state_; }
    const std::string& name() const { return name_; }
    unsigned width() const { return width_; }
    unsigned height() const { return height_; }
private:
    std::string name_;
    unsigned width_, height_;
    WindowState state_ = WindowState::Created;
};
}

int cmdWindowInspect() {
    std::printf("HarmonyOS Window API Foundation (M3.6)\n");
    std::printf("WindowContext       : native window metadata and state model\n");
    std::printf("Properties          : name, width, height\n");
    std::printf("Lifecycle states    : CREATED, SHOWN, HIDDEN, DESTROYED\n");
    std::printf("Operations          : show, hide, resize, destroy\n");
    std::printf("Dimension range     : 1..16384 pixels per axis\n");
    std::printf("ArkTS callable      : no\n");
    std::printf("Display integration : not implemented\n");
    std::printf("VNC integration     : not implemented\n");
    return 0;
}

int cmdWindowCreate(const std::string& name, const std::string& widthText, const std::string& heightText) {
    unsigned width = 0, height = 0;
    if (!safeName(name) || !parseDimension(widthText, width) || !parseDimension(heightText, height)) {
        std::fprintf(stderr, "Window: expected a single-line name and width/height in range 1..16384\n");
        return 64;
    }
    WindowContext window(name, width, height);
    std::printf("Chromo native WindowContext (M3.6)\n");
    std::printf("Name   : %s\n", window.name().c_str());
    std::printf("Size   : %ux%u\n", window.width(), window.height());
    std::printf("State  : %s\n", stateName(window.state()));
    std::printf("Result : native window metadata created\n");
    std::printf("Note   : no display surface, compositor, ArkTS binding, or VNC output is created\n");
    return 0;
}

int cmdWindowDemo() {
    WindowContext window("ChromoDemo", 800, 600);
    std::printf("Chromo native Window API demonstration (M3.6)\n");
    std::printf("create  -> %s (%ux%u)\n", stateName(window.state()), window.width(), window.height());
    if (!window.show()) return 1;
    std::printf("show    -> %s\n", stateName(window.state()));
    if (!window.resize(1024, 768)) return 1;
    std::printf("resize  -> %ux%u\n", window.width(), window.height());
    if (!window.hide()) return 1;
    std::printf("hide    -> %s\n", stateName(window.state()));
    if (!window.show()) return 1;
    std::printf("show    -> %s\n", stateName(window.state()));
    if (!window.destroy()) return 1;
    std::printf("destroy -> %s\n", stateName(window.state()));
    std::printf("Result  : window state sequence passed\n");
    std::printf("Note    : native metadata/state model only; no real display surface or OS window service\n");
    return 0;
}
}
