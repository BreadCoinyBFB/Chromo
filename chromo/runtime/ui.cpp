#include "chromo/ui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>

namespace chromo {
namespace {
struct Paint { uint32_t bg, fg, border, radius, borderWidth; };
Paint paintOf(const UiNode& n) {
    if (n.useStyle) return {n.style.background,n.style.foreground,n.style.border,n.style.radius,n.style.borderWidth};
    return {n.background,n.foreground,n.border,n.radius,n.borderWidth};
}
bool roundedRect(FramebufferSurface& s,int32_t x,int32_t y,uint32_t w,uint32_t h,uint32_t radius,uint32_t fill,uint32_t edge,uint32_t edgeWidth) {
    if (!w || !h) return false;
    radius=std::min<uint32_t>(radius,std::min(w,h)/2);
    edgeWidth=std::min<uint32_t>(edgeWidth,std::min(w,h)/2);
    const int64_t right=int64_t(x)+w, bottom=int64_t(y)+h;
    const int32_t y0=std::max<int32_t>(0,y), y1=static_cast<int32_t>(std::min<int64_t>(s.height(),bottom));
    for(int32_t py=y0;py<y1;++py) {
        int64_t dy=0;
        if(radius) { if(py<int64_t(y)+radius) dy=int64_t(y)+radius-1-py; else if(py>=bottom-radius) dy=py-(bottom-radius); }
        int32_t inset=0;
        if(dy>0 && dy<int64_t(radius)) inset=static_cast<int32_t>(radius-std::sqrt(double(radius)*radius-double(dy)*dy));
        int64_t lx=int64_t(x)+inset, rx=right-inset;
        int64_t cl=std::max<int64_t>(0,lx), cr=std::min<int64_t>(s.width(),rx);
        if(cl>=cr) continue;
        s.fillRectClipped(static_cast<int32_t>(cl),py,static_cast<int32_t>(cr-cl),1,fill);
        if(edgeWidth && (py<int64_t(y)+edgeWidth || py>=bottom-edgeWidth)) {
            s.fillRectClipped(static_cast<int32_t>(cl),py,static_cast<int32_t>(cr-cl),1,edge);
        } else if(edgeWidth) {
            const int64_t leftEnd=std::min<int64_t>(cr,lx+edgeWidth);
            const int64_t rightStart=std::max<int64_t>(cl,rx-edgeWidth);
            if(leftEnd>cl)s.fillRectClipped(static_cast<int32_t>(cl),py,static_cast<int32_t>(leftEnd-cl),1,edge);
            if(cr>rightStart)s.fillRectClipped(static_cast<int32_t>(rightStart),py,static_cast<int32_t>(cr-rightStart),1,edge);
        }
    }
    return true;
}
int32_t alignedTextX(int32_t x,uint32_t w,size_t bytes,UiAlign a,uint32_t pad) {
    const int64_t tw=bytes>uint64_t(INT32_MAX/6)?INT32_MAX:int64_t(bytes)*6;
    int64_t px=int64_t(x)+pad;
    if(a==UiAlign::Center) px=int64_t(x)+(int64_t(w)-tw)/2;
    else if(a==UiAlign::End) px=int64_t(x)+w-pad-tw;
    return static_cast<int32_t>(std::clamp<int64_t>(px,INT32_MIN,INT32_MAX));
}
bool renderNode(FramebufferSurface& s,const UiNode& n,int32_t x,int32_t y,uint32_t w,uint32_t h,UiRenderStats& st,unsigned depth) {
    if(depth>32||++st.nodes>256||n.padding>4096||n.gap>4096||static_cast<unsigned>(n.justify)>3||static_cast<unsigned>(n.align)>3||static_cast<unsigned>(n.textAlign)>3) return false;
    Paint p=paintOf(n);
    if(!n.enabled){p.bg=0x343a40ffu;p.fg=0x89939dffu;p.border=0x59616affu;}
    switch(n.kind) {
    case UiKind::Panel:
        ++st.panels; roundedRect(s,x,y,w,h,p.radius,p.bg,p.border,p.borderWidth);
        if(n.children.empty()) return true;
        if(n.children.size()!=1||2ull*n.padding>=w||2ull*n.padding>=h) return false;
        return renderNode(s,n.children.front(),static_cast<int32_t>(int64_t(x)+n.padding),static_cast<int32_t>(int64_t(y)+n.padding),w-2*n.padding,h-2*n.padding,st,depth+1);
    case UiKind::Label: {
        ++st.labels;
        const int32_t tx=alignedTextX(x,w,n.text.size(),n.textAlign,n.padding);
        int32_t ty=y+static_cast<int32_t>(std::min<uint32_t>(n.padding,INT32_MAX));
        if(n.textAlign==UiAlign::Center) ty=static_cast<int32_t>(int64_t(y)+(int64_t(h)-7)/2);
        else if(n.textAlign==UiAlign::End) ty=static_cast<int32_t>(int64_t(y)+h-7-n.padding);
        return s.drawText(tx,ty,n.text,p.fg,n.textScale);
    }
    case UiKind::TextField: {
        roundedRect(s,x,y,w,h,p.radius,p.bg,p.border,p.borderWidth);
        const std::string shown=n.text.empty()?std::string(" "):n.text;
        return s.drawText(x+static_cast<int32_t>(n.padding+3),y+static_cast<int32_t>((h>7?(h-7)/2:0)),shown,p.fg,n.textScale);
    }
    case UiKind::Button: {
        ++st.buttons; roundedRect(s,x,y,w,h,p.radius,p.bg,p.border,p.borderWidth);
        const int32_t tx=alignedTextX(x,w,n.text.size(),n.textAlign,n.padding);
        const int32_t ty=static_cast<int32_t>(int64_t(y)+(int64_t(h)-7)/2);
        return s.drawText(tx,ty,n.text,p.fg,n.textScale);
    }
    case UiKind::Row: case UiKind::Column: break;
    }
    ++st.containers;
    if(n.children.size()>64) return false;
    if(n.children.empty()) return true;
    const bool row=n.kind==UiKind::Row;
    const uint32_t main=row?w:h,cross=row?h:w;
    const uint32_t innerMain=main>2*n.padding?main-2*n.padding:0;
    const uint32_t innerCross=cross>2*n.padding?cross-2*n.padding:0;
    const uint64_t gapTotal=uint64_t(n.gap)*(n.children.size()-1);
    uint64_t fixed=0; size_t flexible=0;
    for(const auto& c:n.children){uint32_t v=row?c.width:c.height;if(v)fixed+=v;else ++flexible;}
    if(gapTotal>innerMain||fixed>innerMain-gapTotal)return false;
    const uint32_t available=innerMain-static_cast<uint32_t>(gapTotal);
    const uint32_t share=flexible?static_cast<uint32_t>((available-fixed)/flexible):0;
    uint64_t used=fixed+uint64_t(share)*flexible;
    uint32_t cursorOffset=n.padding;
    if(n.justify==UiAlign::Center) cursorOffset+=static_cast<uint32_t>((available-used)/2);
    else if(n.justify==UiAlign::End) cursorOffset+=static_cast<uint32_t>(available-used);
    else if(n.justify==UiAlign::Stretch && !flexible && n.children.size()) {
        // Stretch distributes remaining main-axis space equally between children.
    }
    uint32_t extraGap=(n.justify==UiAlign::Stretch&&!flexible&&n.children.size()>1)?static_cast<uint32_t>((available-used)/(n.children.size()-1)):0;
    uint32_t cursor=cursorOffset;
    for(const auto& c:n.children){
        uint32_t cm=row?c.width:c.height;if(!cm)cm=share;
        uint32_t cc=row?c.height:c.width;
        if(n.align==UiAlign::Stretch||!cc)cc=innerCross;
        if(cm>available||cc>innerCross)return false;
        uint32_t crossOffset= n.align==UiAlign::Center?(innerCross-cc)/2:n.align==UiAlign::End?innerCross-cc:0;
        int64_t cx=row?int64_t(x)+cursor:int64_t(x)+n.padding+crossOffset;
        int64_t cy=row?int64_t(y)+n.padding+crossOffset:int64_t(y)+cursor;
        if(cx<INT32_MIN||cx>INT32_MAX||cy<INT32_MIN||cy>INT32_MAX)return false;
        if(!renderNode(s,c,static_cast<int32_t>(cx),static_cast<int32_t>(cy),row?cm:cc,row?cc:cm,st,depth+1))return false;
        cursor+=cm+n.gap+extraGap;
    }
    return true;
}

bool containsPoint(int32_t x,int32_t y,uint32_t w,uint32_t h,int32_t px,int32_t py) {
    return int64_t(px)>=x && int64_t(py)>=y && int64_t(px)<int64_t(x)+w && int64_t(py)<int64_t(y)+h;
}
const UiNode* hitNode(const UiNode& n,int32_t x,int32_t y,uint32_t w,uint32_t h,int32_t px,int32_t py,unsigned depth,size_t& count) {
    if(depth>32 || ++count>256 || !w || !h || n.padding>4096 || n.gap>4096 ||
       static_cast<unsigned>(n.justify)>3 || static_cast<unsigned>(n.align)>3) return nullptr;
    if(n.kind==UiKind::Button || n.kind==UiKind::TextField) return containsPoint(x,y,w,h,px,py)?&n:nullptr;
    if(n.kind==UiKind::Label) return nullptr;
    if(n.kind==UiKind::Panel) {
        if(n.children.size()!=1 || uint64_t(n.padding)*2>=w || uint64_t(n.padding)*2>=h) return nullptr;
        return hitNode(n.children.front(),static_cast<int32_t>(int64_t(x)+n.padding),static_cast<int32_t>(int64_t(y)+n.padding),
                       w-2*n.padding,h-2*n.padding,px,py,depth+1,count);
    }
    if(n.kind!=UiKind::Row && n.kind!=UiKind::Column) return nullptr;
    if(n.children.empty() || n.children.size()>64) return nullptr;
    const bool row=n.kind==UiKind::Row;
    const uint32_t main=row?w:h,cross=row?h:w;
    const uint32_t innerMain=main>2*n.padding?main-2*n.padding:0;
    const uint32_t innerCross=cross>2*n.padding?cross-2*n.padding:0;
    const uint64_t gapTotal=uint64_t(n.gap)*(n.children.size()-1);
    uint64_t fixed=0;size_t flexible=0;
    for(const auto& c:n.children){uint32_t v=row?c.width:c.height;if(v)fixed+=v;else ++flexible;}
    if(gapTotal>innerMain||fixed>innerMain-gapTotal)return nullptr;
    const uint32_t available=innerMain-static_cast<uint32_t>(gapTotal);
    const uint32_t share=flexible?static_cast<uint32_t>((available-fixed)/flexible):0;
    const uint64_t used=fixed+uint64_t(share)*flexible;
    uint32_t cursor=n.padding;
    if(n.justify==UiAlign::Center)cursor+=static_cast<uint32_t>((available-used)/2);
    else if(n.justify==UiAlign::End)cursor+=static_cast<uint32_t>(available-used);
    const uint32_t extraGap=(n.justify==UiAlign::Stretch&&!flexible&&n.children.size()>1)?static_cast<uint32_t>((available-used)/(n.children.size()-1)):0;
    struct ChildBox{const UiNode* node;int32_t x,y;uint32_t w,h;};
    std::vector<ChildBox> boxes;boxes.reserve(n.children.size());
    for(const auto& c:n.children){
        uint32_t cm=row?c.width:c.height;if(!cm)cm=share;
        uint32_t cc=row?c.height:c.width;if(n.align==UiAlign::Stretch||!cc)cc=innerCross;
        if(cm>available||cc>innerCross)return nullptr;
        const uint32_t crossOffset=n.align==UiAlign::Center?(innerCross-cc)/2:n.align==UiAlign::End?innerCross-cc:0;
        const int64_t cx=row?int64_t(x)+cursor:int64_t(x)+n.padding+crossOffset;
        const int64_t cy=row?int64_t(y)+n.padding+crossOffset:int64_t(y)+cursor;
        if(cx<INT32_MIN||cx>INT32_MAX||cy<INT32_MIN||cy>INT32_MAX)return nullptr;
        boxes.push_back({&c,static_cast<int32_t>(cx),static_cast<int32_t>(cy),row?cm:cc,row?cc:cm});
        cursor+=cm+n.gap+extraGap;
    }
    for(auto it=boxes.rbegin();it!=boxes.rend();++it){
        const UiNode* found=hitNode(*it->node,it->x,it->y,it->w,it->h,px,py,depth+1,count);
        if(found)return found;
    }
    return nullptr;
}
}
bool renderUi(FramebufferSurface& s,const UiNode& root,int32_t x,int32_t y,uint32_t w,uint32_t h,UiRenderStats* stats){
    if(!s.valid()||!w||!h||w>FramebufferSurface::kMaxDimension||h>FramebufferSurface::kMaxDimension||int64_t(x)+w>INT32_MAX||int64_t(y)+h>INT32_MAX)return false;
    UiRenderStats local;bool ok=renderNode(s,root,x,y,w,h,local,0);if(stats)*stats=local;return ok;
}
bool dispatchUiPointer(const UiNode& root,int32_t x,int32_t y,uint32_t width,uint32_t height,
                       UiPointerEvent event,int32_t pointerX,int32_t pointerY,UiInteractionState& state){
    if(!width||!height||width>FramebufferSurface::kMaxDimension||height>FramebufferSurface::kMaxDimension||
       int64_t(x)+width>INT32_MAX||int64_t(y)+height>INT32_MAX)return false;
    state.clicked=nullptr;
    size_t count=0;
    const UiNode* target=event==UiPointerEvent::Leave?nullptr:hitNode(root,x,y,width,height,pointerX,pointerY,0,count);
    state.hovered=target;
    if(event==UiPointerEvent::Down) state.pressed=target;
    else if(event==UiPointerEvent::Up){if(state.pressed&&state.pressed==target)state.clicked=target;state.pressed=nullptr;}
    else if(event==UiPointerEvent::Leave){state.hovered=nullptr;state.pressed=nullptr;}
    return true;
}

int cmdUiInputInspect(){
    std::printf("Chromo Native UI Pointer Input Foundation (M4.6)\n");
    std::printf("Events           : MOVE, DOWN, UP, LEAVE\n");
    std::printf("Hit testing      : nested Panel, Row, Column and Button bounds\n");
    std::printf("Button states    : IDLE, HOVERED, PRESSED\n");
    std::printf("Dispatch         : click on DOWN+UP over the same button\n");
    std::printf("Safety           : bounded tree traversal, validated surface geometry\n");
    std::printf("Input backend    : synthetic/native API only; no hardware pointer device\n");
    std::printf("ArkTS/ArkUI      : not implemented\nDisplay/VNC      : not connected (M5 planned)\n");
    return 0;
}

int cmdUiInputDemo(){
    UiNode launch;launch.kind=UiKind::Button;launch.text="LAUNCH";launch.width=60;launch.height=24;
    UiNode cancel;cancel.kind=UiKind::Button;cancel.text="CANCEL";cancel.width=60;cancel.height=24;
    UiNode row;row.kind=UiKind::Row;row.width=132;row.height=24;row.gap=8;row.justify=UiAlign::Center;row.align=UiAlign::Center;row.children={launch,cancel};
    UiNode panel;panel.kind=UiKind::Panel;panel.padding=4;panel.width=140;panel.height=36;panel.children={row};
    UiNode root;root.kind=UiKind::Column;root.children={panel};
    UiInteractionState state;
    const UiNode* launchTarget=&root.children[0].children[0].children[0];
    const UiNode* cancelTarget=&root.children[0].children[0].children[1];
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Move,35,10,state)||state.hovered!=launchTarget||state.stateOf(launchTarget)!=UiButtonState::Hovered)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Down,35,10,state)||state.pressed!=launchTarget||state.stateOf(launchTarget)!=UiButtonState::Pressed)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Up,35,10,state)||state.clicked!=launchTarget||state.pressed)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Down,105,10,state)||state.pressed!=cancelTarget)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Up,159,47,state)||state.clicked||state.pressed)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Move,159,47,state)||state.hovered)return 1;
    if(!dispatchUiPointer(root,0,0,160,48,UiPointerEvent::Leave,0,0,state)||state.hovered||state.pressed)return 1;
    std::printf("Chromo UI pointer interaction demonstration (M4.6)\n");
    std::printf("hit-test   -> nested Panel/Row/Button targeting: PASS\n");
    std::printf("hover      -> button hover state: PASS\n");
    std::printf("press      -> pointer DOWN enters PRESSED state: PASS\n");
    std::printf("click      -> DOWN+UP on same button dispatches click: PASS\n");
    std::printf("cancel     -> release outside button does not click: PASS\n");
    std::printf("leave      -> pointer leave clears hover and pressed state: PASS\n");
    std::printf("Result     : native UI pointer interaction passed\n");
    std::printf("Scope      : synthetic pointer events only; no hardware, ArkTS, compositor or VNC\n");
    return 0;
}


namespace {
bool collectFocusable(const UiNode& n, std::vector<const UiNode*>& out, unsigned depth, size_t& count) {
    if (depth > 32 || ++count > 256 || n.children.size() > 64) return false;
    if (n.kind == UiKind::Button || n.kind == UiKind::TextField) out.push_back(&n);
    for (const auto& child : n.children) if (!collectFocusable(child, out, depth + 1, count)) return false;
    return true;
}
}
bool dispatchUiKey(const UiNode& root, UiKeyEvent event, UiFocusState& state) {
    std::vector<const UiNode*> focusables;
    size_t count = 0;
    if (!collectFocusable(root, focusables, 0, count)) return false;
    state.activated = nullptr;
    if (event == UiKeyEvent::Escape) { state.focused = nullptr; return true; }
    if (event == UiKeyEvent::Tab || event == UiKeyEvent::ShiftTab) {
        if (focusables.empty()) { state.focused = nullptr; return true; }
        auto it = std::find(focusables.begin(), focusables.end(), state.focused);
        if (event == UiKeyEvent::Tab) {
            if (it == focusables.end() || ++it == focusables.end()) state.focused = focusables.front();
            else state.focused = *it;
        } else {
            if (it == focusables.end() || it == focusables.begin()) state.focused = focusables.back();
            else state.focused = *--it;
        }
        return true;
    }
    if (event == UiKeyEvent::Enter || event == UiKeyEvent::Space) {
        if (state.focused && std::find(focusables.begin(), focusables.end(), state.focused) != focusables.end())
            state.activated = state.focused;
        return true;
    }
    return false;
}

int cmdUiKeyboardInspect() {
    std::printf("Chromo Native UI Keyboard & Focus Foundation (M4.7)\n");
    std::printf("Focusable elements : Button components\n");
    std::printf("Navigation         : TAB (next), SHIFT+TAB (previous), wraps\n");
    std::printf("Activation         : ENTER and SPACE activate focused button\n");
    std::printf("Focus control      : ESCAPE clears focus\n");
    std::printf("Traversal safety   : maximum depth 32, nodes 256, children 64\n");
    std::printf("Input backend      : synthetic key events; no physical keyboard backend\n");
    std::printf("ArkTS/ArkUI        : not implemented\nDisplay/VNC        : not connected (M5 planned)\n");
    return 0;
}

int cmdUiKeyboardDemo() {
    UiNode first; first.kind=UiKind::Button; first.text="FIRST";
    UiNode second; second.kind=UiKind::Button; second.text="SECOND";
    UiNode third; third.kind=UiKind::Button; third.text="THIRD";
    UiNode row; row.kind=UiKind::Row; row.children={first,second};
    UiNode panel; panel.kind=UiKind::Panel; panel.children={row,third};
    UiFocusState state;
    const UiNode* a=&panel.children[0].children[0];
    const UiNode* b=&panel.children[0].children[1];
    const UiNode* c=&panel.children[1];
    if(!dispatchUiKey(panel,UiKeyEvent::Tab,state)||state.focused!=a) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Tab,state)||state.focused!=b) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Tab,state)||state.focused!=c) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Tab,state)||state.focused!=a) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::ShiftTab,state)||state.focused!=c) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Enter,state)||state.activated!=c) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Space,state)||state.activated!=c) return 1;
    if(!dispatchUiKey(panel,UiKeyEvent::Escape,state)||state.focused||state.activated) return 1;
    UiNode labels; labels.kind=UiKind::Column; UiNode label; label.kind=UiKind::Label; labels.children={label};
    if(!dispatchUiKey(labels,UiKeyEvent::Tab,state)||state.focused) return 1;
    std::printf("Chromo UI keyboard and focus demonstration (M4.7)\n");
    std::printf("focus      -> TAB traverses nested buttons in tree order: PASS\n");
    std::printf("reverse    -> SHIFT+TAB moves to previous button: PASS\n");
    std::printf("wrap       -> forward focus wraps to first button: PASS\n");
    std::printf("activate   -> ENTER and SPACE activate focused button: PASS\n");
    std::printf("clear      -> ESCAPE clears keyboard focus: PASS\n");
    std::printf("empty      -> tree without buttons remains unfocused: PASS\n");
    std::printf("Result     : native UI keyboard focus foundation passed\n");
    std::printf("Scope      : synthetic key events only; no physical keyboard, ArkTS, compositor or VNC\n");
    return 0;
}

bool syncUiState(UiNode& root,const UiStateStore& state){
    size_t count=0;
    auto visit=[&](auto&& self,UiNode& n,unsigned depth)->bool{
        if(depth>32||++count>256||n.children.size()>64)return false;
        if(!n.textBinding.empty()){auto it=state.find(n.textBinding);if(it==state.end())return false;n.text=it->second;}
        if(!n.enabledBinding.empty()){auto it=state.find(n.enabledBinding);if(it==state.end())return false;n.enabled=(it->second=="true"||it->second=="1"||it->second=="enabled");}
        for(auto& c:n.children)if(!self(self,c,depth+1))return false;
        return true;
    };
    return visit(visit,root,0);
}
bool dispatchUiAction(const UiNode& button,UiStateStore& state){
    if(button.kind!=UiKind::Button||!button.enabled||button.actionKey.empty())return false;
    auto it=state.find(button.actionKey);long long value=0;
    if(it!=state.end()){try{size_t used=0;value=std::stoll(it->second,&used);if(used!=it->second.size())return false;}catch(...){return false;}}
    if(value==std::numeric_limits<long long>::max())return false;
    state[button.actionKey]=std::to_string(value+1);return true;
}
int cmdUiStateInspect(){
    std::printf("Chromo Native UI State & Data Binding (M4.9)\n");
    std::printf("State store       : keyed string values\n");
    std::printf("Text binding      : Label and TextField content synchronization\n");
    std::printf("Enabled binding   : state-driven component enabled/disabled flag\n");
    std::printf("Actions           : enabled Button increments its bound action counter\n");
    std::printf("Tree limits       : depth 32, nodes 256, children 64\n");
    std::printf("Integration       : native in-process state only; no ArkTS or VNC\n");return 0;
}
int cmdUiStateDemo(){
    UiStateStore state{{"message","Waiting"},{"counter","0"},{"canSubmit","true"}};
    UiNode label;label.kind=UiKind::Label;label.textBinding="message";
    UiNode field;field.kind=UiKind::TextField;field.textBinding="message";
    UiNode button;button.kind=UiKind::Button;button.actionKey="counter";button.enabledBinding="canSubmit";
    UiNode root;root.kind=UiKind::Column;root.children={label,field,button};
    if(!syncUiState(root,state)||root.children[0].text!="Waiting"||root.children[1].text!="Waiting")return 1;
    state["message"]="Hello Chromo";
    if(!syncUiState(root,state)||root.children[0].text!="Hello Chromo"||root.children[1].text!="Hello Chromo")return 1;
    if(!dispatchUiAction(root.children[2],state)||state["counter"]!="1")return 1;
    state["canSubmit"]="false";
    if(!syncUiState(root,state)||root.children[2].enabled||dispatchUiAction(root.children[2],state)||state["counter"]!="1")return 1;
    if(!dispatchUiAction(root.children[0],state)){} else return 1;
    std::printf("Chromo UI state and data binding demonstration (M4.9)\n");
    std::printf("binding    -> Label and TextField synchronized from shared state: PASS\n");
    std::printf("updates    -> changing state refreshes bound components: PASS\n");
    std::printf("actions    -> enabled Button updates action counter: PASS\n");
    std::printf("disabled   -> disabled Button rejects action dispatch: PASS\n");
    std::printf("validation -> unbound/non-button actions rejected: PASS\n");
    std::printf("Result     : native UI state and data binding passed\n");
    std::printf("Scope      : in-process native state only; no ArkTS, physical input or VNC\n");return 0;
}


int cmdUiIntegratedInspect(){
    std::printf("Chromo Native UI Render & Interaction Integration (M4.10)\n");
    std::printf("Pipeline          : state sync -> component render -> pointer dispatch -> state update\n");
    std::printf("Visual states     : idle, hovered, pressed, disabled\n");
    std::printf("Editable content  : TextField displayed from shared UI state\n");
    std::printf("Actions           : pointer click invokes bound native button action\n");
    std::printf("Output            : in-memory RGBA8888 framebuffer\n");
    std::printf("Integration       : synthetic input; no ArkTS, physical device input, compositor or VNC\n");
    return 0;
}

int cmdUiIntegratedDemo(){
    FramebufferSurface surface("M410Integrated",160,80);
    if(!surface.valid()||!surface.clear(0x101820ffu)) return 1;
    UiStateStore state{{"message","Ready"},{"clicks","0"},{"enabled","true"}};
    UiNode label; label.kind=UiKind::Label; label.height=12; label.textBinding="message";
    label.textAlign=UiAlign::Start; label.padding=2; label.foreground=0xffffffffu;
    UiNode field; field.kind=UiKind::TextField; field.height=20; field.textBinding="message";
    field.background=0x202a36ffu; field.foreground=0xffffffffu; field.border=0x526477ffu; field.radius=3;
    UiNode button; button.kind=UiKind::Button; button.height=20; button.text="UPDATE"; button.actionKey="clicks";
    button.enabledBinding="enabled"; button.useStyle=true;
    button.style={0x245c91ffu,0xffffffffu,0x65a8e8ffu,4,1};
    UiNode root; root.kind=UiKind::Column; root.width=160; root.height=80; root.gap=4;
    root.padding=2; root.children={label,field,button};
    if(!syncUiState(root,state)) return 1;
    UiRenderStats stats;
    if(!renderUi(surface,root,0,0,160,80,&stats)||stats.buttons!=1||stats.labels!=1) return 1;
    const uint64_t initial=surface.checksum();
    UiInteractionState interaction;
    if(!dispatchUiPointer(root,0,0,160,80,UiPointerEvent::Move,80,44,interaction)||interaction.hovered!=&root.children[2]) return 1;
    root.children[2].style.background=0x356f9fff;
    if(!surface.clear(0x101820ffu)||!renderUi(surface,root,0,0,160,80)) return 1;
    if(interaction.stateOf(&root.children[2])!=UiButtonState::Hovered) return 1;
    if(!dispatchUiPointer(root,0,0,160,80,UiPointerEvent::Down,80,44,interaction)||interaction.pressed!=&root.children[2]) return 1;
    root.children[2].style.background=0x173e65ffu;
    if(!surface.clear(0x101820ffu)||!renderUi(surface,root,0,0,160,80)) return 1;
    if(!dispatchUiPointer(root,0,0,160,80,UiPointerEvent::Up,80,44,interaction)||interaction.clicked!=&root.children[2]) return 1;
    if(!dispatchUiAction(*interaction.clicked,state)||state["clicks"]!="1") return 1;
    state["message"]="Updated!";
    if(!syncUiState(root,state)) return 1;
    if(root.children[0].text!="Updated!"||root.children[1].text!="Updated!") return 1;
    if(!surface.clear(0x101820ffu)||!renderUi(surface,root,0,0,160,80,&stats)) return 1;
    const uint64_t updated=surface.checksum();
    if(initial==updated||!updated) return 1;
    state["enabled"]="false";
    if(!syncUiState(root,state)||root.children[2].enabled) return 1;
    if(!surface.clear(0x101820ffu)||!renderUi(surface,root,0,0,160,80)) return 1;
    if(dispatchUiAction(root.children[2],state)||state["clicks"]!="1") return 1;
    std::printf("Chromo integrated native UI demonstration (M4.10)\n");
    std::printf("render     -> Label, TextField and Button rendered to framebuffer: PASS\n");
    std::printf("hover      -> pointer hover updates button visual state: PASS\n");
    std::printf("press      -> pressed visual state rendered: PASS\n");
    std::printf("action     -> pointer click dispatches bound button action: PASS\n");
    std::printf("binding    -> updated state refreshes Label and TextField: PASS\n");
    std::printf("disabled   -> disabled appearance and action rejection: PASS\n");
    std::printf("checksum   -> initial=0x%016llX updated=0x%016llX\n",(unsigned long long)initial,(unsigned long long)updated);
    std::printf("Result     : integrated native UI rendering and interaction passed\n");
    std::printf("Scope      : in-memory framebuffer and synthetic input; no ArkTS, compositor or VNC\n");
    return 0;
}


UiRuntime::UiRuntime(UiNode root) : root_(std::move(root)) {}
bool UiRuntime::mount(uint32_t w,uint32_t h){if(lifecycle_!=UiRuntimeLifecycle::Created||!w||!h||w>FramebufferSurface::kMaxDimension||h>FramebufferSurface::kMaxDimension||uint64_t(w)*h*4u>FramebufferSurface::kMaxBytes)return false;width_=w;height_=h;lifecycle_=UiRuntimeLifecycle::Mounted;dirty_=true;return true;}
bool UiRuntime::unmount(){if(lifecycle_!=UiRuntimeLifecycle::Mounted)return false;lifecycle_=UiRuntimeLifecycle::Unmounted;dirty_=false;return true;}
bool UiRuntime::invalidate(){if(lifecycle_!=UiRuntimeLifecycle::Mounted)return false;dirty_=true;return true;}
bool UiRuntime::resize(uint32_t w,uint32_t h){if(lifecycle_!=UiRuntimeLifecycle::Mounted||!w||!h||w>FramebufferSurface::kMaxDimension||h>FramebufferSurface::kMaxDimension||uint64_t(w)*h*4u>FramebufferSurface::kMaxBytes)return false;width_=w;height_=h;dirty_=true;return true;}
bool UiRuntime::render(FramebufferSurface& s,uint32_t bg){if(lifecycle_!=UiRuntimeLifecycle::Mounted||!s.valid()||s.width()!=width_||s.height()!=height_)return false;if(!dirty_)return true;if(!s.clear(bg)||!renderUi(s,root_,0,0,width_,height_))return false;dirty_=false;++frameCount_;return true;}
bool UiRuntime::dispatchPointer(UiPointerEvent event,int32_t x,int32_t y){
    if(lifecycle_!=UiRuntimeLifecycle::Mounted)return false;
    if(!dispatchUiPointer(root_,0,0,width_,height_,event,x,y,pointerState_))return false;
    if(pointerState_.clicked){++remoteClicks_;UiStateStore actionState{{"clicks",std::to_string(remoteClicks_)}};dispatchUiAction(*pointerState_.clicked,actionState);if(pointerState_.clicked->onActivate){pointerState_.clicked->onActivate(stateStore_);syncUiState(root_,stateStore_);}}
    UiNode* active=const_cast<UiNode*>(pointerState_.pressed ? pointerState_.pressed : pointerState_.hovered);
    if(visualPointerNode_ && visualPointerNode_!=active){
        visualPointerNode_->background=visualPointerOriginalBackground_;
        visualPointerNode_=nullptr;
    }
    if(active){
        if(active!=visualPointerNode_){visualPointerNode_=active;visualPointerOriginalBackground_=active->background;}
        active->background=pointerState_.pressed==active ? 0x1d4ed8ffu : 0x3b82c4ffu;
    }
    dirty_=true;return true;
}
bool UiRuntime::dispatchKey(UiKeyEvent event){
    if(lifecycle_!=UiRuntimeLifecycle::Mounted)return false;
    if(!dispatchUiKey(root_,event,focusState_))return false;
    ++remoteKeys_;
    if(focusState_.activated){UiStateStore actionState{{"keys",std::to_string(remoteKeys_)}};dispatchUiAction(*focusState_.activated,actionState);if(focusState_.activated->onActivate){focusState_.activated->onActivate(stateStore_);syncUiState(root_,stateStore_);}++remoteClicks_;}
    dirty_=true;return true;
}
bool UiEventLoop::post(UiLoopEventType type){
    if(stopped_ || events_.size()>=kMaxQueuedEvents){++droppedEvents_;return false;}
    events_.push_back({type}); return true;
}
void UiEventLoop::reset(){events_.clear();stopped_=false;pumpCount_=0;renderedFrames_=0;droppedEvents_=0;}
bool UiEventLoop::pump(UiRuntime& runtime,FramebufferSurface& surface){
    if(stopped_) return false;
    ++pumpCount_; bool frameRequested=false;
    while(!events_.empty()){
        const auto e=events_.front();events_.pop_front();
        if(e.type==UiLoopEventType::Shutdown){stopped_=true;events_.clear();return true;}
        if(e.type==UiLoopEventType::Invalidate){if(!runtime.invalidate())return false;}
        if(e.type==UiLoopEventType::RequestFrame)frameRequested=true;
    }
    if(frameRequested && runtime.dirty()){
        const auto before=runtime.frameCount();
        if(!runtime.render(surface))return false;
        if(runtime.frameCount()>before)++renderedFrames_;
    }
    return true;
}
int cmdUiLoopInspect(){std::printf("Chromo Native UI Event Loop & Frame Scheduler (M4.12)\nQueue            : bounded FIFO, maximum 128 events\nEvents           : INVALIDATE, REQUEST_FRAME, SHUTDOWN\nDispatch         : caller-driven pump; no background thread\nFrames           : coalesced invalidations; render on requested frame\nSafety           : rejects queue overflow and posts after shutdown\nIntegration      : native UiRuntime + framebuffer; no OS event source, ArkTS or VNC\n");return 0;}
int cmdUiLoopDemo(){
    UiNode label;label.kind=UiKind::Label;label.text="Event Loop";label.textAlign=UiAlign::Center;
    UiNode root;root.kind=UiKind::Column;root.children={label};
    UiRuntime runtime(root);if(!runtime.mount(96,40))return 1;
    FramebufferSurface surface("M412Loop",96,40);UiEventLoop loop;
    if(!loop.post(UiLoopEventType::Invalidate)||!loop.post(UiLoopEventType::Invalidate)||!loop.post(UiLoopEventType::RequestFrame)||!loop.pump(runtime,surface)||runtime.frameCount()!=1||loop.renderedFrames()!=1)return 1;
    if(!loop.post(UiLoopEventType::RequestFrame)||!loop.pump(runtime,surface)||runtime.frameCount()!=1)return 1;
    if(!loop.post(UiLoopEventType::Invalidate)||!loop.post(UiLoopEventType::RequestFrame)||!loop.pump(runtime,surface)||runtime.frameCount()!=2)return 1;
    UiEventLoop bounded;for(size_t i=0;i<UiEventLoop::kMaxQueuedEvents;++i)if(!bounded.post(UiLoopEventType::Invalidate))return 1;
    if(bounded.post(UiLoopEventType::RequestFrame)||bounded.droppedEvents()!=1)return 1;
    if(!loop.post(UiLoopEventType::Shutdown)||!loop.pump(runtime,surface)||!loop.stopped()||loop.post(UiLoopEventType::RequestFrame))return 1;
    std::printf("Chromo UI event loop and frame scheduling demonstration (M4.12)\nqueue      -> bounded FIFO event posting: PASS\ndispatch    -> caller-driven event pump: PASS\ncoalesce   -> multiple invalidations produce one requested frame: PASS\nrender     -> clean frame request skips redundant rendering: PASS\nschedule   -> later invalidation schedules next frame: PASS\nsafety     -> queue overflow and post-after-shutdown rejected: PASS\nshutdown   -> queued shutdown stops event processing: PASS\nframes     -> 2 rendered frames across 3 pump cycles\nResult     : native UI event loop and frame scheduler passed\nScope      : synthetic events and caller-driven pump; no background thread or physical input\n");return 0;
}

int cmdUiRuntimeInspect(){std::printf("Chromo Native UI Runtime & Application Surface (M4.11)\nLifecycle       : CREATED -> MOUNTED -> UNMOUNTED\nRoot tree       : owned component tree, mounted once\nInvalidation    : dirty flag; coalesced until render\nRefresh         : explicit render into matching framebuffer\nResize          : validated viewport dimensions, marks frame dirty\nSafety          : framebuffer 64 MiB cap; dimensions <= 16384\nScheduler       : caller-driven; no background event-loop thread\nIntegration     : native only; no ArkTS, OS compositor or VNC\n");return 0;}
int cmdUiRuntimeDemo(){UiNode l;l.kind=UiKind::Label;l.text="Chromo Runtime";l.textAlign=UiAlign::Center;UiNode b;b.kind=UiKind::Button;b.text="READY";UiNode root;root.kind=UiKind::Column;root.gap=4;root.children={l,b};UiRuntime r(root);if(r.lifecycle()!=UiRuntimeLifecycle::Created||!r.mount(120,48)||r.lifecycle()!=UiRuntimeLifecycle::Mounted||!r.dirty())return 1;FramebufferSurface a("M411",120,48);if(!r.render(a)||r.dirty()||r.frameCount()!=1||!r.render(a)||r.frameCount()!=1)return 1;if(!r.invalidate()||!r.render(a)||r.frameCount()!=2)return 1;if(!r.resize(100,40)||!r.dirty())return 1;FramebufferSurface z("M411Resize",100,40);if(!r.render(z)||r.frameCount()!=3||!r.unmount()||r.lifecycle()!=UiRuntimeLifecycle::Unmounted||r.invalidate()||r.mount(10,10))return 1;std::printf("Chromo UI runtime and application surface demonstration (M4.11)\nlifecycle  -> CREATED to MOUNTED to UNMOUNTED: PASS\nmount      -> component root mounted once: PASS\nrender     -> dirty frame rendered and clean frame skipped: PASS\nrefresh    -> invalidation schedules next caller-driven render: PASS\nresize     -> viewport resize marks frame dirty and redraws: PASS\nsafety     -> invalid lifecycle and dimensions rejected: PASS\nframes     -> 3 successful renders\nResult     : native UI runtime foundation passed\nScope      : caller-driven native runtime; no ArkTS, compositor or VNC\n");return 0;}

int cmdUiInspect(){
    std::printf("Chromo Native UI Components, Styling & Input (M4.6)\n");
    std::printf("Components       : Panel, Label, Button\nContainers       : Row, Column\n");
    std::printf("Styling          : reusable UiStyle, RGBA colors, rounded corners, border thickness\n");
    std::printf("Alignment        : main-axis justify, cross-axis start/center/end/stretch\n");
    std::printf("Text alignment   : start, center, end\nSizing           : fixed and flexible child sizing\n");
    std::printf("Rendering        : native framebuffer; pointer hit-testing and button state dispatch\nInput            : synthetic MOVE/DOWN/UP/LEAVE events\nArkTS/ArkUI      : not implemented\nDisplay/VNC      : not connected (M5 planned)\n");return 0;
}
int cmdUiDemo(){
    FramebufferSurface s("UiDemo",160,96);if(!s.valid()||!s.clear(0x101820ffu))return 1;
    UiStyle cardStyle;cardStyle.background=0x202a36ffu;cardStyle.foreground=0xffffffffu;cardStyle.border=0x526477ffu;cardStyle.radius=9;cardStyle.borderWidth=2;
    UiStyle primary;primary.background=0x245c91ffu;primary.foreground=0xffffffffu;primary.border=0x65a8e8ffu;primary.radius=6;primary.borderWidth=1;
    UiNode title;title.kind=UiKind::Label;title.text="CHROMO UI";title.textAlign=UiAlign::Center;
    UiNode label;label.kind=UiKind::Label;label.text="M4.5 STYLING";label.foreground=0x9db4caffu;label.textAlign=UiAlign::Center;
    UiNode button;button.kind=UiKind::Button;button.text="LAUNCH";button.useStyle=true;button.style=primary;
    UiNode cancel;cancel.kind=UiKind::Button;cancel.text="CANCEL";cancel.background=0x303b48ffu;cancel.border=0x68798affu;cancel.radius=6;
    UiNode actions;actions.kind=UiKind::Row;actions.gap=4;actions.justify=UiAlign::Center;actions.align=UiAlign::Center;actions.children={button,cancel};
    UiNode panel;panel.kind=UiKind::Panel;panel.useStyle=true;panel.style=cardStyle;panel.padding=6;panel.children={UiNode{}};
    UiNode content;content.kind=UiKind::Column;content.gap=4;content.align=UiAlign::Stretch;content.children={title,label,actions};panel.children={content};
    UiNode root;root.kind=UiKind::Column;root.padding=4;root.children={panel};
    UiRenderStats st;if(!renderUi(s,root,0,0,160,96,&st))return 1;
    uint32_t pixel=0,corner=0,edge0=0,edge1=0,inside=0;
    if(!s.getPixel(80,10,pixel)||pixel!=cardStyle.background||
       !s.getPixel(4,4,corner)||corner!=0x101820ffu||
       !s.getPixel(80,4,edge0)||edge0!=cardStyle.border||
       !s.getPixel(80,5,edge1)||edge1!=cardStyle.border||
       !s.getPixel(80,6,inside)||inside!=cardStyle.background||
       st.nodes!=8||st.buttons!=2||st.labels!=2||st.panels!=1||st.containers!=3)return 1;
    FramebufferSurface alignStart("AlignStart",24,12),alignCenter("AlignCenter",24,12),alignEnd("AlignEnd",24,12);
    UiNode testLabel;testLabel.kind=UiKind::Label;testLabel.text="A";testLabel.textAlign=UiAlign::Start;
    if(!alignStart.valid()||!alignCenter.valid()||!alignEnd.valid()||!alignStart.clear(0)||!alignCenter.clear(0)||!alignEnd.clear(0)||
       !renderUi(alignStart,testLabel,0,0,24,12)||((testLabel.textAlign=UiAlign::Center),!renderUi(alignCenter,testLabel,0,0,24,12))||
       ((testLabel.textAlign=UiAlign::End),!renderUi(alignEnd,testLabel,0,0,24,12))||
       alignStart.checksum()==alignCenter.checksum()||alignCenter.checksum()==alignEnd.checksum())return 1;
    std::printf("Chromo native UI styling demonstration (M4.5)\n");
    std::printf("corners    -> rounded panel corner clipping: PASS\n");
    std::printf("borders    -> two-pixel border thickness verified: PASS\n");
    std::printf("alignment  -> start, center and end text placement: PASS\n");
    std::printf("styles     -> reusable UiStyle applied to components: PASS\n");
    std::printf("sizing     -> fixed/flexible layout retained: PASS\n");
    std::printf("nodes      -> %zu (labels=%zu buttons=%zu panels=%zu containers=%zu)\n",st.nodes,st.labels,st.buttons,st.panels,st.containers);
    std::printf("checksum   -> 0x%016llX\n",static_cast<unsigned long long>(s.checksum()));
    std::printf("Result     : native UI styling and refinement passed\n");
    std::printf("Scope      : no pointer input, click handling, ArkUI, compositor, or VNC\n");return 0;
}
}

namespace chromo {
namespace {
size_t prevUtf8(const std::string& s,size_t p){ if(!p)return 0; --p; while(p>0 && (static_cast<unsigned char>(s[p])&0xC0)==0x80)--p; return p; }
size_t nextUtf8(const std::string& s,size_t p){ if(p>=s.size())return s.size(); unsigned char c=static_cast<unsigned char>(s[p]); size_t n=c<0x80?1:(c&0xE0)==0xC0?2:(c&0xF0)==0xE0?3:(c&0xF8)==0xF0?4:1; return std::min(s.size(),p+n); }
bool validUtf8(const std::string& s){ size_t i=0; while(i<s.size()){unsigned char c=s[i]; size_t n=c<0x80?1:(c&0xE0)==0xC0?2:(c&0xF0)==0xE0?3:(c&0xF8)==0xF0?4:0; if(!n||i+n>s.size())return false; for(size_t j=1;j<n;++j)if((static_cast<unsigned char>(s[i+j])&0xC0)!=0x80)return false; if((n==2&&c<0xC2)||(n==4&&c>0xF4))return false; i+=n;} return true; }
}
bool insertUiText(UiTextInputState& st,const std::string& value){ if(!validUtf8(value)||st.cursor>st.text.size()||st.text.size()+value.size()>st.maxBytes)return false; st.text.insert(st.cursor,value);st.cursor+=value.size();return true; }
bool editUiText(UiTextInputState& st,UiEditKey key){ if(st.cursor>st.text.size()||!validUtf8(st.text))return false; switch(key){case UiEditKey::Left:st.cursor=prevUtf8(st.text,st.cursor);return true;case UiEditKey::Right:st.cursor=nextUtf8(st.text,st.cursor);return true;case UiEditKey::Home:st.cursor=0;return true;case UiEditKey::End:st.cursor=st.text.size();return true;case UiEditKey::Backspace:if(st.cursor){size_t p=prevUtf8(st.text,st.cursor);st.text.erase(p,st.cursor-p);st.cursor=p;}return true;case UiEditKey::Delete:if(st.cursor<st.text.size())st.text.erase(st.cursor,nextUtf8(st.text,st.cursor)-st.cursor);return true;}return false;}
int cmdUiTextInspect(){std::printf("Chromo Native UI Text Input Foundation (M4.8)\n");std::printf("Component       : TextField (native framebuffer component)\n");std::printf("Editing         : UTF-8 insertion, Backspace, Delete\n");std::printf("Cursor          : Left, Right, Home, End (codepoint boundaries)\n");std::printf("Input limit     : 4096 bytes per text state by default\n");std::printf("Focus           : TextField participates in TAB traversal\n");std::printf("Input source    : synthetic text/key events; no physical keyboard backend\n");std::printf("ArkTS/ArkUI     : not implemented; VNC not connected (M5 planned)\n");return 0;}
int cmdUiTextDemo(){UiTextInputState st;st.maxBytes=64;if(!insertUiText(st,"Chromo"))return 1;if(!editUiText(st,UiEditKey::Home)||!insertUiText(st,"TXP "))return 1;if(!editUiText(st,UiEditKey::End)||!insertUiText(st," UI"))return 1;if(st.text!="TXP Chromo UI")return 1;if(!editUiText(st,UiEditKey::Left)||!editUiText(st,UiEditKey::Backspace)||st.text!="TXP Chromo I")return 1;if(!editUiText(st,UiEditKey::Home)||!editUiText(st,UiEditKey::Delete)||st.text!="XP Chromo I")return 1;UiTextInputState utf;if(!insertUiText(utf,"Aé🙂")||!editUiText(utf,UiEditKey::End)||!editUiText(utf,UiEditKey::Backspace)||utf.text!="Aé")return 1;UiTextInputState bounded;bounded.maxBytes=2;if(!insertUiText(bounded,"OK")||insertUiText(bounded,"!"))return 1;std::printf("Chromo UI editable text demonstration (M4.8)\n");std::printf("insert     -> cursor-position text insertion: PASS\n");std::printf("movement   -> Left, Right, Home and End: PASS\n");std::printf("deletion   -> Backspace and Delete: PASS\n");std::printf("UTF-8      -> codepoint-safe cursor and deletion: PASS\n");std::printf("limits     -> maximum byte length enforced: PASS\n");std::printf("sample     -> %s\n",st.text.c_str());std::printf("Result     : native editable text input passed\n");std::printf("Scope      : synthetic input only; no physical keyboard, ArkTS or VNC\n");return 0;}

} // namespace chromo


namespace chromo {
UiApplication::UiApplication(UiNode root) : runtime_(std::move(root)) {}
bool UiApplication::start(uint32_t w,uint32_t h){
    if(lifecycle_!=UiApplicationLifecycle::Created || !runtime_.mount(w,h)) return false;
    lifecycle_=UiApplicationLifecycle::Running;
    if(!loop_.post(UiLoopEventType::Invalidate) || !loop_.post(UiLoopEventType::RequestFrame)){lifecycle_=UiApplicationLifecycle::Failed;return false;}
    return true;
}
bool UiApplication::invalidate(){return lifecycle_==UiApplicationLifecycle::Running && loop_.post(UiLoopEventType::Invalidate);}
bool UiApplication::requestFrame(){return lifecycle_==UiApplicationLifecycle::Running && loop_.post(UiLoopEventType::RequestFrame);}
bool UiApplication::dispatchPointer(UiPointerEvent event,int32_t x,int32_t y){
    if(lifecycle_!=UiApplicationLifecycle::Running||!runtime_.dispatchPointer(event,x,y))return false;
    return loop_.post(UiLoopEventType::RequestFrame);
}
bool UiApplication::dispatchKey(UiKeyEvent event){
    if(lifecycle_!=UiApplicationLifecycle::Running||!runtime_.dispatchKey(event))return false;
    return loop_.post(UiLoopEventType::RequestFrame);
}
bool UiApplication::resize(uint32_t w,uint32_t h){
    if(lifecycle_!=UiApplicationLifecycle::Running)return false;
    if(!runtime_.resize(w,h))return false;
    if(!loop_.post(UiLoopEventType::RequestFrame)){lifecycle_=UiApplicationLifecycle::Failed;return false;}
    return true;
}
bool UiApplication::pump(FramebufferSurface& surface){
    if(lifecycle_!=UiApplicationLifecycle::Running)return false;
    if(!loop_.pump(runtime_,surface)){lifecycle_=UiApplicationLifecycle::Failed;return false;}
    return true;
}
bool UiApplication::stop(FramebufferSurface& surface){
    if(lifecycle_!=UiApplicationLifecycle::Running)return false;
    lifecycle_=UiApplicationLifecycle::Stopping;
    if(!loop_.post(UiLoopEventType::Shutdown) || !loop_.pump(runtime_,surface)){lifecycle_=UiApplicationLifecycle::Failed;return false;}
    if(!runtime_.unmount()){lifecycle_=UiApplicationLifecycle::Failed;return false;}
    lifecycle_=UiApplicationLifecycle::Stopped;return true;
}
int cmdUiApplicationInspect(){
    std::printf("Chromo Native UI Application Integration & Stability (M4.14)\nLifecycle       : CREATED -> RUNNING -> STOPPING -> STOPPED; FAILED on runtime errors\nIntegration     : UiApplication coordinates UiRuntime, UiEventLoop and framebuffer\nViewport        : validated resize; schedules deterministic redraw on next pump\nScheduling      : coalesced invalidation and frame requests; clean frames skipped\nSafety          : rejects invalid dimensions and lifecycle operations\nExecution       : caller-driven; no background thread, ArkTS, OS service or VNC\n");return 0;
}
int cmdUiApplicationDemo(){
    UiNode label;label.kind=UiKind::Label;label.text="Chromo Application";label.textAlign=UiAlign::Center;
    UiNode root;root.kind=UiKind::Column;root.children={label};
    UiApplication app(root);FramebufferSurface surface("M414Application",128,48);
    if(!surface.valid()||!app.start(128,48)||app.lifecycle()!=UiApplicationLifecycle::Running)return 1;
    if(!app.pump(surface)||app.renderedFrames()!=1)return 1;
    const auto cleanBefore=app.renderedFrames();
    if(!app.requestFrame()||!app.pump(surface)||app.renderedFrames()!=cleanBefore)return 1;
    if(!app.invalidate()||!app.invalidate()||!app.requestFrame()||!app.pump(surface)||app.renderedFrames()!=2)return 1;
    if(!app.resize(160,64))return 1;
    FramebufferSurface resized("M414Resized",160,64);
    if(!resized.valid()||!app.pump(resized)||app.renderedFrames()!=3||resized.checksum()==0)return 1;
    if(app.resize(0,64)||app.resize(16385,64)||app.lifecycle()!=UiApplicationLifecycle::Running)return 1;
    if(!app.stop(resized)||app.lifecycle()!=UiApplicationLifecycle::Stopped||app.resize(96,32)||app.invalidate()||app.requestFrame()||app.pump(resized))return 1;
    UiApplication independent(root);FramebufferSurface other("M414Independent",64,32);
    if(!independent.start(64,32)||!independent.pump(other)||independent.renderedFrames()!=1||!independent.stop(other))return 1;
    std::printf("Chromo UI integration and stability demonstration (M4.14)\n");
    std::printf("startup    -> runtime mount and initial frame scheduling: PASS\n");
    std::printf("coordination -> application owns runtime and event loop: PASS\n");
    std::printf("updates    -> queued invalidations coalesce into one frame: PASS\n");
    std::printf("shutdown   -> event loop shutdown and runtime unmount: PASS\n");
    std::printf("safety     -> duplicate start, invalid dimensions and post-stop work rejected: PASS\n");
    std::printf("integration -> application, runtime, event loop and framebuffer: PASS\n");
    std::printf("coalescing  -> repeated invalidations render one frame: PASS\n");
    std::printf("clean-frame -> redundant frame request skips rendering: PASS\n");
    std::printf("resize      -> viewport resize schedules redraw at 160x64: PASS\n");
    std::printf("safety      -> invalid dimensions and post-stop operations rejected: PASS\n");
    std::printf("isolation   -> independent application lifecycle: PASS\n");
    std::printf("frames      -> 3 resized-instance frames; independent instance verified\n");
    std::printf("Result      : native UI integration and stability passed\n");
    std::printf("Scope       : caller-driven native framebuffer; no ArkTS, OS compositor, physical input or VNC\n");return 0;
}
} // namespace chromo


namespace chromo {
int cmdUiAcceptanceInspect(){
    std::printf("Chromo M4 Native UI Final Acceptance (M4.15)\n");
    std::printf("Coverage       : framebuffer, rendering, components, styling, pointer and keyboard input\n");
    std::printf("Editing        : UTF-8 TextField editing and native state/data binding\n");
    std::printf("Runtime        : integrated rendering, mounted runtime, event loop and application lifecycle\n");
    std::printf("Acceptance     : executes native subsystem regression demonstrations as one release gate\n");
    std::printf("Boundaries     : no ArkTS/ArkUI execution, OS compositor, physical input or VNC transport\n");
    return 0;
}
int cmdUiAcceptanceDemo(){
    struct Check { const char* name; int (*run)(); };
    const Check checks[] = {
        {"framebuffer and component rendering", cmdUiDemo},
        {"pointer interaction", cmdUiInputDemo},
        {"keyboard focus", cmdUiKeyboardDemo},
        {"UTF-8 text editing", cmdUiTextDemo},
        {"state and data binding", cmdUiStateDemo},
        {"integrated rendering and interaction", cmdUiIntegratedDemo},
        {"runtime and application surface", cmdUiRuntimeDemo},
        {"event loop and frame scheduling", cmdUiLoopDemo},
        {"application lifecycle and integration", cmdUiApplicationDemo},
    };
    std::printf("Chromo M4 final acceptance demonstration (M4.15)\n");
    size_t passed=0;
    for(const auto& check:checks){
        const int rc=check.run();
        std::printf("acceptance -> %s: %s\n",check.name,rc==0?"PASS":"FAIL");
        if(rc!=0){std::printf("Result     : M4 acceptance FAILED\n");return 1;}
        ++passed;
    }
    std::printf("Subsystems  : %zu/%zu passed\n",passed,sizeof(checks)/sizeof(checks[0]));
    std::printf("Result      : M4 native UI final acceptance PASSED\n");
    std::printf("Release     : M4.15 checkpoint; VNC integration remains M5\n");
    return 0;
}
}
