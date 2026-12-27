#pragma once
#include "chromo/surface.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <deque>
#include <functional>

namespace chromo {
enum class UiKind { Panel, Label, Button, TextField, Row, Column };
enum class UiAlign { Start, Center, End, Stretch };
struct UiStyle {
    uint32_t background = 0x202a36ffu;
    uint32_t foreground = 0xffffffffu;
    uint32_t border = 0x526477ffu;
    uint32_t radius = 0;
    uint32_t borderWidth = 1;
};
using UiStateStore = std::unordered_map<std::string, std::string>;
struct UiNode {
    UiKind kind = UiKind::Panel;
    std::string text;
    uint32_t width = 0;   // 0 = flexible on main axis / fill on cross axis
    uint32_t height = 0;
    uint32_t padding = 0;
    uint32_t gap = 0;
    uint32_t background = 0x202a36ffu;
    uint32_t foreground = 0xffffffffu;
    uint32_t border = 0x526477ffu;
    uint32_t radius = 0;
    uint32_t borderWidth = 1;
    UiAlign justify = UiAlign::Start; // Row/Column main axis
    UiAlign align = UiAlign::Stretch; // Row/Column cross axis
    UiAlign textAlign = UiAlign::Center; // Label/Button text alignment
    bool useStyle = false;
    bool enabled = true;
    std::string textBinding;
    std::string enabledBinding;
    std::string actionKey;
    uint32_t textScale = 1;
    std::function<void(UiStateStore&)> onActivate;
    UiStyle style;
    std::vector<UiNode> children;
};
enum class UiPointerEvent { Move, Down, Up, Leave };
enum class UiButtonState { Idle, Hovered, Pressed };
enum class UiKeyEvent { Tab, ShiftTab, Enter, Space, Escape };
enum class UiEditKey { Left, Right, Home, End, Backspace, Delete };
struct UiTextInputState { std::string text; size_t cursor = 0; size_t maxBytes = 4096; };
bool insertUiText(UiTextInputState& state, const std::string& utf8);
bool editUiText(UiTextInputState& state, UiEditKey key);
struct UiFocusState {
    const UiNode* focused = nullptr;
    const UiNode* activated = nullptr;
};
struct UiInteractionState {
    const UiNode* hovered = nullptr;
    const UiNode* pressed = nullptr;
    const UiNode* clicked = nullptr;
    UiButtonState stateOf(const UiNode* node) const {
        if (node && pressed == node) return UiButtonState::Pressed;
        if (node && hovered == node) return UiButtonState::Hovered;
        return UiButtonState::Idle;
    }
};
bool syncUiState(UiNode& root, const UiStateStore& state);
bool dispatchUiAction(const UiNode& button, UiStateStore& state);
struct UiRenderStats { size_t nodes = 0, labels = 0, buttons = 0, panels = 0, containers = 0; };
enum class UiRuntimeLifecycle { Created, Mounted, Unmounted };
class UiRuntime {
public:
    explicit UiRuntime(UiNode root);
    bool mount(uint32_t width, uint32_t height);
    bool unmount(); bool invalidate(); bool resize(uint32_t width, uint32_t height);
    bool render(FramebufferSurface& surface, uint32_t background = 0x101820ffu);
    bool dispatchPointer(UiPointerEvent event, int32_t x, int32_t y);
    bool dispatchKey(UiKeyEvent event);
    UiRuntimeLifecycle lifecycle() const { return lifecycle_; }
    const UiStateStore& stateStore() const { return stateStore_; }
    bool dirty() const { return dirty_; } uint64_t frameCount() const { return frameCount_; }
    uint32_t width() const { return width_; } uint32_t height() const { return height_; }
private:
    UiNode root_; UiRuntimeLifecycle lifecycle_ = UiRuntimeLifecycle::Created;
    uint32_t width_ = 0, height_ = 0; bool dirty_ = true; uint64_t frameCount_ = 0;
    UiInteractionState pointerState_; UiFocusState focusState_; uint64_t remoteClicks_ = 0, remoteKeys_ = 0;
    UiNode* visualPointerNode_ = nullptr; uint32_t visualPointerOriginalBackground_ = 0;
    UiStateStore stateStore_;
};
enum class UiLoopEventType { Invalidate, RequestFrame, Shutdown };
struct UiLoopEvent { UiLoopEventType type = UiLoopEventType::Invalidate; };
class UiEventLoop {
public:
    static constexpr size_t kMaxQueuedEvents = 128;
    bool post(UiLoopEventType type);
    bool pump(UiRuntime& runtime, FramebufferSurface& surface);
    void reset();
    bool stopped() const { return stopped_; }
    size_t queued() const { return events_.size(); }
    uint64_t pumpCount() const { return pumpCount_; }
    uint64_t renderedFrames() const { return renderedFrames_; }
    uint64_t droppedEvents() const { return droppedEvents_; }
private:
    std::deque<UiLoopEvent> events_;
    bool stopped_ = false;
    uint64_t pumpCount_ = 0, renderedFrames_ = 0, droppedEvents_ = 0;
};
bool renderUi(FramebufferSurface& surface, const UiNode& root, int32_t x, int32_t y,
              uint32_t width, uint32_t height, UiRenderStats* stats = nullptr);
bool dispatchUiPointer(const UiNode& root, int32_t x, int32_t y, uint32_t width, uint32_t height,
                       UiPointerEvent event, int32_t pointerX, int32_t pointerY,
                       UiInteractionState& state);
bool dispatchUiKey(const UiNode& root, UiKeyEvent event, UiFocusState& state);
int cmdUiInspect();
int cmdUiDemo();
int cmdUiInputInspect();
int cmdUiInputDemo();
int cmdUiKeyboardInspect();
int cmdUiKeyboardDemo();
int cmdUiTextInspect();
int cmdUiTextDemo();
int cmdUiStateInspect();
int cmdUiStateDemo();
int cmdUiIntegratedInspect();
int cmdUiIntegratedDemo();
int cmdUiRuntimeInspect();
int cmdUiRuntimeDemo();
int cmdUiLoopInspect();
int cmdUiLoopDemo();

enum class UiApplicationLifecycle { Created, Running, Stopping, Stopped, Failed };
class UiApplication {
public:
    explicit UiApplication(UiNode root);
    bool start(uint32_t width, uint32_t height);
    bool invalidate();
    bool requestFrame();
    bool dispatchPointer(UiPointerEvent event, int32_t x, int32_t y);
    bool dispatchKey(UiKeyEvent event);
    bool resize(uint32_t width, uint32_t height);
    bool pump(FramebufferSurface& surface);
    bool stop(FramebufferSurface& surface);
    UiApplicationLifecycle lifecycle() const { return lifecycle_; }
    uint64_t renderedFrames() const { return loop_.renderedFrames(); }
    size_t queuedEvents() const { return loop_.queued(); }
private:
    UiRuntime runtime_;
    UiEventLoop loop_;
    UiApplicationLifecycle lifecycle_ = UiApplicationLifecycle::Created;
};
int cmdUiApplicationInspect();
int cmdUiApplicationDemo();
int cmdUiAcceptanceInspect();
int cmdUiAcceptanceDemo();
}
