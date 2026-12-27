#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include "chromo/abc.h"
#include <vector>

namespace chromo {
enum class ArkUiComponentKind { Column, Row, Text, Button, Image, TextInput };
struct ArkUiProperty { std::string name; std::string value; };
struct ArkUiComponentDescriptor { ArkUiComponentKind kind; std::string name; size_t maxProperties; bool container; };
struct ArkUiNode { uint32_t id=0; ArkUiComponentKind kind=ArkUiComponentKind::Column; uint32_t parent=0; std::string text; std::vector<ArkUiProperty> properties; std::vector<uint32_t> children; };
class ArkUiComponentRegistry {
public:
 static constexpr size_t kMaxComponents=32, kMaxProperties=16;
 ArkUiComponentRegistry();
 bool registerComponent(const ArkUiComponentDescriptor& descriptor);
 const ArkUiComponentDescriptor* find(const std::string& name) const;
 size_t size() const { return descriptors_.size(); }
private: std::vector<ArkUiComponentDescriptor> descriptors_;
};
class ArkUiComponentTree {
public:
 static constexpr size_t kMaxNodes=256, kMaxDepth=32;
 explicit ArkUiComponentTree(const ArkUiComponentRegistry& registry):registry_(registry){}
 uint32_t create(const std::string& type, uint32_t parent=0, const std::string& text="");
 const ArkUiNode* find(uint32_t id) const;
 bool remove(uint32_t id);
 size_t size() const { return nodes_.size(); }
 size_t depth(uint32_t id) const;
 bool valid() const;
private:
 const ArkUiComponentRegistry& registry_; std::vector<ArkUiNode> nodes_; uint32_t nextId_=1;
};
int cmdArkUiM12Inspect();
int cmdArkUiM12Demo();
}

namespace chromo {
struct ArkUiConstraints { int32_t minWidth=0,minHeight=0,maxWidth=4096,maxHeight=4096; };
struct ArkUiRect { int32_t x=0,y=0,width=0,height=0; };
struct ArkUiLayoutBox { uint32_t nodeId=0; ArkUiRect rect; };
struct ArkUiRenderCommand { uint32_t nodeId=0; std::string component; ArkUiRect rect; std::string text; };
class ArkUiLayoutEngine {
public:
 static constexpr int32_t kMaxDimension=4096;
 bool calculate(const ArkUiComponentTree& tree, int32_t width, int32_t height, const ArkUiConstraints& constraints={});
 const ArkUiLayoutBox* find(uint32_t nodeId) const;
 const std::vector<ArkUiLayoutBox>& boxes() const { return boxes_; }
 bool valid() const { return valid_; }
private: std::vector<ArkUiLayoutBox> boxes_; bool valid_=false;
};
class ArkUiRenderer {
public:
 static constexpr size_t kMaxCommands=256;
 bool build(const ArkUiComponentTree& tree, const ArkUiLayoutEngine& layout);
 const std::vector<ArkUiRenderCommand>& commands() const { return commands_; }
 bool valid() const { return valid_; }
private: std::vector<ArkUiRenderCommand> commands_; bool valid_=false;
};
int cmdArkUiM12LayoutDemo();

enum class ArkUiEventType { PointerDown, PointerUp, KeyDown };
struct ArkUiEvent { ArkUiEventType type=ArkUiEventType::PointerDown; int32_t x=0,y=0; int32_t key=0; };
struct ArkUiStateEntry { uint32_t nodeId=0; std::string key; std::string value; };
class ArkUiEventSystem {
public:
 static constexpr size_t kMaxQueuedEvents=128;
 bool enqueue(const ArkUiEvent& event);
 bool dispatchOne(const ArkUiComponentTree& tree, const ArkUiLayoutEngine& layout, uint32_t& target);
 size_t pending() const { return queue_.size(); }
private: std::vector<ArkUiEvent> queue_;
};
class ArkUiComponentState {
public:
 static constexpr size_t kMaxEntries=128, kMaxValueBytes=1024;
 bool set(uint32_t nodeId,const std::string& key,const std::string& value);
 const std::string* get(uint32_t nodeId,const std::string& key) const;
 bool eraseNode(uint32_t nodeId);
 uint64_t revision() const { return revision_; }
private: std::vector<ArkUiStateEntry> entries_; uint64_t revision_=0;
};
class ArkUiInteractionEngine {
public:
 bool process(const ArkUiEvent& event,const ArkUiComponentTree& tree,const ArkUiLayoutEngine& layout,ArkUiComponentState& state,uint32_t& target);
 uint32_t focusedNode() const { return focused_; }
 uint64_t interactionCount() const { return interactions_; }
private: uint32_t focused_=0, pressed_=0; uint64_t interactions_=0;
};
int cmdArkUiM12InteractionDemo();
}

namespace chromo {
struct ArkUiMethodBinding { uint32_t nodeId=0; std::string className; std::string methodName; uint32_t codeOffset=0; };
class ArkUiAbcBindingCatalog {
public:
 static constexpr size_t kMaxBindings=128;
 bool bind(const ArkUiComponentTree& tree,uint32_t nodeId,const AbcMemberInfo& method);
 const ArkUiMethodBinding* find(uint32_t nodeId,const std::string& methodName) const;
 size_t size() const { return bindings_.size(); }
private: std::vector<ArkUiMethodBinding> bindings_;
};
class ArkUiRuntime {
public:
 bool initialize(const ArkUiComponentTree& tree,int32_t width,int32_t height,const ArkUiConstraints& constraints={});
 bool dispatch(const ArkUiEvent& event,const ArkUiComponentTree& tree,uint32_t& target);
 bool rebuild(const ArkUiComponentTree& tree);
 const ArkUiLayoutEngine& layout() const { return layout_; }
 const ArkUiRenderer& renderer() const { return renderer_; }
 ArkUiComponentState& state() { return state_; }
 ArkUiInteractionEngine& interactions() { return interactions_; }
 bool ready() const { return ready_; }
private:
 int32_t width_=0,height_=0; ArkUiConstraints constraints_; ArkUiLayoutEngine layout_; ArkUiRenderer renderer_; ArkUiComponentState state_; ArkUiInteractionEngine interactions_; bool ready_=false;
};
int cmdArkUiM12FinalDemo();
}
