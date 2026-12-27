#include "chromo/arkui.h"
#include <algorithm>
#include <cstdio>

namespace chromo {
namespace {
const char* kindName(ArkUiComponentKind k) { switch(k){case ArkUiComponentKind::Column:return "Column";case ArkUiComponentKind::Row:return "Row";case ArkUiComponentKind::Text:return "Text";case ArkUiComponentKind::Button:return "Button";case ArkUiComponentKind::Image:return "Image";case ArkUiComponentKind::TextInput:return "TextInput";} return "Unknown"; }
bool validName(const std::string& s){return !s.empty()&&s.size()<=64&&std::all_of(s.begin(),s.end(),[](unsigned char c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_';});}
}
ArkUiComponentRegistry::ArkUiComponentRegistry(){
 registerComponent({ArkUiComponentKind::Column,"Column",8,true}); registerComponent({ArkUiComponentKind::Row,"Row",8,true});
 registerComponent({ArkUiComponentKind::Text,"Text",8,false}); registerComponent({ArkUiComponentKind::Button,"Button",12,false});
 registerComponent({ArkUiComponentKind::Image,"Image",12,false}); registerComponent({ArkUiComponentKind::TextInput,"TextInput",12,false});
}
bool ArkUiComponentRegistry::registerComponent(const ArkUiComponentDescriptor& d){if(!validName(d.name)||d.maxProperties>kMaxProperties||descriptors_.size()>=kMaxComponents||find(d.name))return false;descriptors_.push_back(d);return true;}
const ArkUiComponentDescriptor* ArkUiComponentRegistry::find(const std::string& n)const{for(const auto& d:descriptors_)if(d.name==n)return &d;return nullptr;}
uint32_t ArkUiComponentTree::create(const std::string& type,uint32_t parent,const std::string& text){const auto*d=registry_.find(type);if(!d||nodes_.size()>=kMaxNodes||text.size()>4096)return 0; if(parent){auto*p=const_cast<ArkUiNode*>(find(parent));if(!p)return 0;const auto*pd=registry_.find(kindName(p->kind));if(!pd||!pd->container||depth(parent)>=kMaxDepth)return 0;}else if(!nodes_.empty())return 0;ArkUiNode n;n.id=nextId_++;n.kind=d->kind;n.parent=parent;n.text=text;nodes_.push_back(n);if(parent){auto p=std::find_if(nodes_.begin(),nodes_.end(),[&](const ArkUiNode&x){return x.id==parent;});if(p==nodes_.end())return 0;p->children.push_back(n.id);}return n.id;}
const ArkUiNode* ArkUiComponentTree::find(uint32_t id)const{for(const auto&n:nodes_)if(n.id==id)return &n;return nullptr;}
size_t ArkUiComponentTree::depth(uint32_t id)const{size_t d=0;const ArkUiNode*n=find(id);while(n&&n->parent&&d<=kMaxDepth){++d;n=find(n->parent);}return n?d:kMaxDepth+1;}
bool ArkUiComponentTree::remove(uint32_t id){auto it=std::find_if(nodes_.begin(),nodes_.end(),[&](const ArkUiNode&n){return n.id==id;});if(it==nodes_.end())return false;std::vector<uint32_t> doomed{id};for(size_t i=0;i<doomed.size();++i){auto*n=find(doomed[i]);if(n)doomed.insert(doomed.end(),n->children.begin(),n->children.end());if(doomed.size()>kMaxNodes)return false;}if(it->parent){auto p=std::find_if(nodes_.begin(),nodes_.end(),[&](const ArkUiNode&n){return n.id==it->parent;});if(p!=nodes_.end())p->children.erase(std::remove(p->children.begin(),p->children.end(),id),p->children.end());}nodes_.erase(std::remove_if(nodes_.begin(),nodes_.end(),[&](const ArkUiNode&n){return std::find(doomed.begin(),doomed.end(),n.id)!=doomed.end();}),nodes_.end());return true;}
bool ArkUiComponentTree::valid()const{if(nodes_.size()>kMaxNodes)return false;size_t roots=0;for(const auto&n:nodes_){const auto*d=registry_.find(kindName(n.kind));if(!d)return false;if(!n.parent)++roots;else{const auto*p=find(n.parent);if(!p||std::find(p->children.begin(),p->children.end(),n.id)==p->children.end())return false;}if(depth(n.id)>kMaxDepth)return false;for(auto c:n.children){const auto*ch=find(c);if(!ch||ch->parent!=n.id)return false;}}return nodes_.empty()||roots==1;}
int cmdArkUiM12Inspect(){std::printf("Chromo ArkUI Compatibility Foundations (M12.1-M12.3)\nArchitecture : bounded component registry and retained component tree\nBuilt-ins   : Column, Row, Text, Button, Image, TextInput\nLimits      : 32 component descriptors, 256 nodes, depth 32, 16 properties\nIntegration : native UI renderer adapter is a later milestone; ArkTS decorators/imports not executed\n");return 0;}
int cmdArkUiM12Demo(){ArkUiComponentRegistry r;ArkUiComponentTree t(r);uint32_t root=t.create("Column");uint32_t row=t.create("Row",root);uint32_t label=t.create("Text",row,"Chromo");uint32_t button=t.create("Button",row,"Launch");bool architecture=root&&r.size()==6;bool registry=r.find("Button")&&!r.registerComponent({ArkUiComponentKind::Button,"Button",1,false});bool tree=label&&button&&t.valid()&&t.size()==4&&t.depth(button)==2;bool bad=!t.create("Missing",root)&&!t.create("Text",999,"bad");bool remove=t.remove(row)&&t.size()==1&&t.valid();std::printf("Chromo ArkUI M12 first-batch demonstration\n[M12.1] architecture profile and bounded model: %s\n[M12.2] built-in component registry and duplicate rejection: %s\n[M12.3] parent-child tree, lookup, depth and subtree removal: %s\n[Safety] invalid component/parent rejection and tree invariants: %s\n",architecture?"PASS":"FAIL",registry?"PASS":"FAIL",tree&&remove?"PASS":"FAIL",bad?"PASS":"FAIL");std::printf("Component descriptors: %zu\nTree nodes before removal: 4\nTree nodes after subtree removal: %zu\nScope: component metadata/tree only; no ArkTS execution or native ArkUI rendering yet\nResult: %s\n",r.size(),t.size(),architecture&&registry&&tree&&remove&&bad?"PASS":"FAIL");return architecture&&registry&&tree&&remove&&bad?0:1;}

bool ArkUiLayoutEngine::calculate(const ArkUiComponentTree& tree,int32_t width,int32_t height,const ArkUiConstraints& c){
 boxes_.clear();valid_=false;if(!tree.valid()||width<=0||height<=0||width>kMaxDimension||height>kMaxDimension||c.minWidth<0||c.minHeight<0||c.maxWidth<c.minWidth||c.maxHeight<c.minHeight||c.maxWidth>kMaxDimension||c.maxHeight>kMaxDimension||width<c.minWidth||height<c.minHeight||width>c.maxWidth||height>c.maxHeight)return false;
 const auto* root=tree.find(1);if(!root)return false;struct Work{const ArkUiNode*n;ArkUiRect r;};std::vector<Work> stack{{root,{0,0,width,height}}};
 while(!stack.empty()){auto w=stack.back();stack.pop_back();if(boxes_.size()>=ArkUiRenderer::kMaxCommands)return false;boxes_.push_back({w.n->id,w.r});if(w.r.width<0||w.r.height<0)return false;
  const size_t count=w.n->children.size();if(!count)continue;bool row=w.n->kind==ArkUiComponentKind::Row;int32_t available=row?w.r.width:w.r.height;int32_t each=available/static_cast<int32_t>(count);int32_t rem=available%static_cast<int32_t>(count);int32_t cursor=row?w.r.x:w.r.y;
  for(auto it=w.n->children.rbegin();it!=w.n->children.rend();++it){const auto* child=tree.find(*it);if(!child)return false;int32_t slot=each+(rem>0?1:0);if(rem>0)--rem;ArkUiRect cr=row?ArkUiRect{cursor,w.r.y,slot,w.r.height}:ArkUiRect{w.r.x,cursor,w.r.width,slot};cursor+=slot;stack.push_back({child,cr});}
 }
 std::sort(boxes_.begin(),boxes_.end(),[](const auto&a,const auto&b){return a.nodeId<b.nodeId;});valid_=boxes_.size()==tree.size();return valid_;
}
const ArkUiLayoutBox* ArkUiLayoutEngine::find(uint32_t id)const{for(const auto&b:boxes_)if(b.nodeId==id)return &b;return nullptr;}
bool ArkUiRenderer::build(const ArkUiComponentTree& tree,const ArkUiLayoutEngine& layout){commands_.clear();valid_=false;if(!tree.valid()||!layout.valid()||tree.size()>kMaxCommands)return false;for(uint32_t id=1;id<=ArkUiComponentTree::kMaxNodes;++id){const auto*n=tree.find(id);if(!n)continue;const auto*b=layout.find(id);if(!b)return false;commands_.push_back({id,kindName(n->kind),b->rect,n->text});}valid_=commands_.size()==tree.size();return valid_;}
int cmdArkUiM12LayoutDemo(){ArkUiComponentRegistry r;ArkUiComponentTree t(r);auto root=t.create("Column");auto row=t.create("Row",root);t.create("Text",row,"Hello");t.create("Button",row,"Continue");ArkUiLayoutEngine l;ArkUiConstraints c{100,80,800,600};bool layout=l.calculate(t,400,300,c);auto* rb=l.find(row);bool boxes=layout&&l.boxes().size()==4&&rb&&rb->rect.width==400&&rb->rect.height==300;ArkUiRenderer renderer;bool rendered=renderer.build(t,l)&&renderer.commands().size()==4;const size_t boxCount=l.boxes().size();const size_t commandCount=renderer.commands().size();bool reject=!l.calculate(t,900,300,c)&&!renderer.build(t,l);std::printf("Chromo ArkUI M12 layout/render demonstration\n[M12.4] component sizing and positioning: %s\n[M12.5] bounded layout constraints: %s\n[M12.6] retained render-command generation: %s\n[Safety] invalid dimensions and stale layout rejection: %s\nLayout boxes: %zu\nRender commands: %zu\nScope: deterministic layout and render-command list; no GPU/native display backend or ArkTS execution\nResult: %s\n",boxes?"PASS":"FAIL",layout?"PASS":"FAIL",rendered?"PASS":"FAIL",reject?"PASS":"FAIL",boxCount,commandCount,boxes&&rendered&&reject?"PASS":"FAIL");return boxes&&rendered&&reject?0:1;}


bool ArkUiEventSystem::enqueue(const ArkUiEvent& e){
 if(queue_.size()>=kMaxQueuedEvents||e.x<0||e.y<0||e.key<0||e.key>0x10ffff)return false;
 queue_.push_back(e);return true;
}
bool ArkUiEventSystem::dispatchOne(const ArkUiComponentTree& tree,const ArkUiLayoutEngine& layout,uint32_t& target){
 if(queue_.empty()||!tree.valid()||!layout.valid())return false;
 ArkUiEvent e=queue_.front();queue_.erase(queue_.begin());target=0;
 if(e.type==ArkUiEventType::KeyDown)return true;
 for(auto it=tree.size();it>0;--it){(void)it;}
 for(const auto& box:layout.boxes()){
  const auto* n=tree.find(box.nodeId);if(!n||n->children.size())continue;
  if(e.x>=box.rect.x&&e.y>=box.rect.y&&e.x<box.rect.x+box.rect.width&&e.y<box.rect.y+box.rect.height){target=n->id;}
 }
 return true;
}
bool ArkUiComponentState::set(uint32_t id,const std::string& key,const std::string& value){
 if(!id||key.empty()||key.size()>64||value.size()>kMaxValueBytes)return false;
 for(auto& e:entries_)if(e.nodeId==id&&e.key==key){if(e.value!=value){e.value=value;++revision_;}return true;}
 if(entries_.size()>=kMaxEntries)return false;
 entries_.push_back({id,key,value});++revision_;return true;
}
const std::string* ArkUiComponentState::get(uint32_t id,const std::string& key)const{for(const auto&e:entries_)if(e.nodeId==id&&e.key==key)return &e.value;return nullptr;}
bool ArkUiComponentState::eraseNode(uint32_t id){auto old=entries_.size();entries_.erase(std::remove_if(entries_.begin(),entries_.end(),[&](const auto&e){return e.nodeId==id;}),entries_.end());if(old!=entries_.size())++revision_;return old!=entries_.size();}
bool ArkUiInteractionEngine::process(const ArkUiEvent&e,const ArkUiComponentTree&t,const ArkUiLayoutEngine&l,ArkUiComponentState&s,uint32_t&target){
 target=0;if(!t.valid()||!l.valid())return false;
 if(e.type==ArkUiEventType::KeyDown){if(e.key==13&&focused_){target=focused_;++interactions_;return s.set(focused_,"activated","true");}return true;}
 ArkUiEventSystem hit; if(!hit.enqueue(e)||!hit.dispatchOne(t,l,target))return false;
 if(e.type==ArkUiEventType::PointerDown){pressed_=target;if(target)focused_=target;return true;}
 if(e.type==ArkUiEventType::PointerUp){if(target&&target==pressed_){++interactions_;bool ok=s.set(target,"activated","true");pressed_=0;return ok;}pressed_=0;return true;}
 return true;
}
int cmdArkUiM12InteractionDemo(){
 ArkUiComponentRegistry r;ArkUiComponentTree t(r);auto root=t.create("Column");auto label=t.create("Text",root,"Chromo");auto button=t.create("Button",root,"Tap me");
 ArkUiLayoutEngine layout;bool laid=layout.calculate(t,320,240,ArkUiConstraints{0,0,1024,1024});
 ArkUiEventSystem events;uint32_t eventTarget=0;bool queued=events.enqueue({ArkUiEventType::PointerDown,10,10,0})&&events.dispatchOne(t,layout,eventTarget);
 ArkUiComponentState state;bool stateOk=state.set(label,"text","Ready")&&state.set(button,"enabled","true");auto rev=state.revision();bool bounded=!state.set(button,"oversize",std::string(1025,'x'));
 ArkUiInteractionEngine interaction;uint32_t target=0;bool down=interaction.process({ArkUiEventType::PointerDown,10,10,0},t,layout,state,target);bool up=interaction.process({ArkUiEventType::PointerUp,10,10,0},t,layout,state,target);const auto* activated=state.get(button,"activated");bool click=down&&up&&target==button&&activated&&*activated=="true"&&interaction.interactionCount()==1;
 bool key=interaction.process({ArkUiEventType::KeyDown,0,0,13},t,layout,state,target)&&target==button;
 bool overflow=true;for(size_t i=0;i<ArkUiEventSystem::kMaxQueuedEvents;++i)overflow=overflow&&events.enqueue({ArkUiEventType::KeyDown,0,0,13});overflow=overflow&&!events.enqueue({ArkUiEventType::KeyDown,0,0,13});
 std::printf("Chromo ArkUI M12 interaction demonstration\n[M12.7] bounded pointer/keyboard event queue and dispatch: %s\n[M12.8] component state storage, revisions and value limits: %s\n[M12.9] pointer activation, focus and keyboard interaction: %s\n[Safety] event queue overflow and oversized state rejection: %s\nEvent target: %u\nState revision: %llu (initial updates: %llu)\nInteraction count: %llu\nScope: deterministic in-process event/state model; no VNC/framebuffer input bridge or ArkTS event handlers\nResult: %s\n",queued&&eventTarget==button?"PASS":"FAIL",stateOk&&rev==2?"PASS":"FAIL",click&&key?"PASS":"FAIL",overflow&&bounded?"PASS":"FAIL",eventTarget,(unsigned long long)state.revision(),(unsigned long long)rev,(unsigned long long)interaction.interactionCount(),laid&&queued&&stateOk&&click&&key&&overflow&&bounded?"PASS":"FAIL");
 return laid&&queued&&stateOk&&click&&key&&overflow&&bounded?0:1;
}

}


namespace chromo {
bool ArkUiAbcBindingCatalog::bind(const ArkUiComponentTree& tree,uint32_t nodeId,const AbcMemberInfo& method){
 if(!tree.find(nodeId)||!method.method||!method.hasCode||method.className.empty()||method.name.empty()||method.className.size()>256||method.name.size()>128||bindings_.size()>=kMaxBindings)return false;
 for(const auto& b:bindings_)if(b.nodeId==nodeId&&b.methodName==method.name)return false;
 bindings_.push_back({nodeId,method.className,method.name,method.codeOffset});return true;
}
const ArkUiMethodBinding* ArkUiAbcBindingCatalog::find(uint32_t id,const std::string& name)const{for(const auto& b:bindings_)if(b.nodeId==id&&b.methodName==name)return &b;return nullptr;}
bool ArkUiRuntime::initialize(const ArkUiComponentTree& tree,int32_t width,int32_t height,const ArkUiConstraints& c){
 ready_=false;width_=width;height_=height;constraints_=c;if(!layout_.calculate(tree,width,height,c)||!renderer_.build(tree,layout_))return false;ready_=true;return true;
}
bool ArkUiRuntime::rebuild(const ArkUiComponentTree& tree){if(!ready_||!layout_.calculate(tree,width_,height_,constraints_))return false;return renderer_.build(tree,layout_);}
bool ArkUiRuntime::dispatch(const ArkUiEvent& event,const ArkUiComponentTree& tree,uint32_t& target){
 if(!ready_||!interactions_.process(event,tree,layout_,state_,target)) return false;
 return rebuild(tree);
}
int cmdArkUiM12FinalDemo(){
 ArkUiComponentRegistry registry;ArkUiComponentTree tree(registry);auto root=tree.create("Column");auto heading=tree.create("Text",root,"Chromo runtime");auto button=tree.create("Button",root,"Launch");
 ArkUiRuntime runtime;bool integrated=runtime.initialize(tree,360,240,ArkUiConstraints{0,0,1024,1024})&&runtime.renderer().commands().size()==3;
 uint32_t target=0;bool pointer=runtime.dispatch({ArkUiEventType::PointerDown,10,200,0},tree,target)&&target==heading; // first child occupies upper half
 bool key=runtime.dispatch({ArkUiEventType::KeyDown,0,0,13},tree,target)&&target==heading;
 AbcMemberInfo callback;callback.method=true;callback.hasCode=true;callback.className="EntryAbility";callback.name="onClick";callback.codeOffset=0x120;
 ArkUiAbcBindingCatalog bindings;bool bound=bindings.bind(tree,button,callback);const auto* resolved=bindings.find(button,"onClick");
 bool reject=!bindings.bind(tree,999,callback)&&!bindings.bind(tree,button,callback);
 bool result=integrated&&pointer&&key&&bound&&resolved&&resolved->className=="EntryAbility"&&reject&&runtime.renderer().commands().size()==3;
 std::printf("Chromo ArkUI M12 final integration demonstration\n[M12.10] integrated component/layout/state/event/render runtime: %s\n[M12.11] ABC method-metadata to component binding catalog: %s\n[M12.12] final integration and bounded rejection checks: %s\n[Safety] invalid node and duplicate binding rejection: %s\nComponent nodes: %zu\nRender commands: %zu\nABC/UI metadata bindings: %zu\nInteraction count: %llu\nScope: in-process integration and ABC method metadata binding only; bound ABC methods are not invoked and no native ArkUI/GPU backend is provided\nResult: %s\n",integrated&&pointer&&key?"PASS":"FAIL",bound&&resolved?"PASS":"FAIL",result?"PASS":"FAIL",reject?"PASS":"FAIL",tree.size(),runtime.renderer().commands().size(),bindings.size(),(unsigned long long)runtime.interactions().interactionCount(),result?"PASS":"FAIL");
 return result?0:1;
}
}
