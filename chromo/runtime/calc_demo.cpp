#include "chromo/calc_demo.h"
#include "chromo/surface.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

namespace chromo {
namespace {
struct CalcState { std::string expression, result; };
class ExpressionParser {
public:
    explicit ExpressionParser(const std::string& s):s_(s){}
    bool parse(double& out) { pos_=0; if(s_.empty() || s_.size()>256) return false; if(!expr(out)) return false; ws(); return pos_==s_.size() && std::isfinite(out); }
private:
    void ws(){while(pos_<s_.size()&&(s_[pos_]==' '||s_[pos_]=='\t'))++pos_;}
    bool expr(double& v){if(!term(v))return false;for(;;){ws();if(pos_>=s_.size()||(s_[pos_]!='+'&&s_[pos_]!='-'))return true;char op=s_[pos_++];double r;if(!term(r))return false;v=op=='+'?v+r:v-r;if(!std::isfinite(v))return false;}}
    bool term(double& v){if(!factor(v))return false;for(;;){ws();if(pos_>=s_.size()||(s_[pos_]!='*'&&s_[pos_]!='/'))return true;char op=s_[pos_++];double r;if(!factor(r))return false;if(op=='/'&&r==0)return false;v=op=='*'?v*r:v/r;if(!std::isfinite(v))return false;}}
    bool factor(double& v){ws();if(pos_<s_.size()&&(s_[pos_]=='+'||s_[pos_]=='-')){char sign=s_[pos_++];if(!factor(v))return false;if(sign=='-')v=-v;return true;}if(pos_<s_.size()&&s_[pos_]=='('){++pos_;if(!expr(v))return false;ws();if(pos_>=s_.size()||s_[pos_++]!=')')return false;return true;}if(pos_>=s_.size())return false;const char* begin=s_.c_str()+pos_;char* end=nullptr;v=std::strtod(begin,&end);if(end==begin)return false;pos_+=static_cast<size_t>(end-begin);return std::isfinite(v);}
    const std::string& s_; size_t pos_=0;
};
std::string evaluate(const std::string& expression){double value=0;if(!ExpressionParser(expression).parse(value))return {};std::ostringstream out;out<<std::setprecision(12)<<value;std::string s=out.str();if(s.find('.')!=std::string::npos&&s.find('e')==std::string::npos){while(!s.empty()&&s.back()=='0')s.pop_back();if(!s.empty()&&s.back()=='.')s.pop_back();}return s;}
bool isOperator(char c){return c=='+'||c=='-'||c=='*'||c=='/';}
void applyKey(CalcState& s,const std::string& key){
    if(key=="C"){s.expression.clear();s.result.clear();return;}
    if(key=="D"){if(!s.expression.empty())s.expression.pop_back();s.result=s.expression.empty()?std::string{}:evaluate(s.expression);return;}
    if(key=="="){std::string r=evaluate(s.expression);if(!r.empty()){s.expression=r;s.result.clear();}return;}
    if(key.size()!=1)return;
    char c=key[0];
    if(isOperator(c)){
        if(!s.expression.empty()&&isOperator(s.expression.back()))s.expression.pop_back();
        if(s.expression.empty()&&(c=='*'||c=='/'))return;
        s.expression.push_back(c);s.result=evaluate(s.expression);return;
    }
    if((c>='0'&&c<='9')||c=='.'){
        bool hasOperator=false;for(char x:s.expression)if(isOperator(x)){hasOperator=true;break;}
        if(!s.expression.empty()&&s.result.empty()&&!hasOperator)s.expression.clear();
        if(c=='.'){
            size_t start=s.expression.find_last_of("+-*/");start=start==std::string::npos?0:start+1;
            if(s.expression.find('.',start)!=std::string::npos)return;
            if(s.expression.empty()||isOperator(s.expression.back()))s.expression.push_back('0');
        }
        if(s.expression.size()<128)s.expression.push_back(c);
        s.result=evaluate(s.expression);
    }
}
UiNode label(std::string text,uint32_t h,uint32_t color,uint32_t scale=1,UiAlign align=UiAlign::Start){UiNode n;n.kind=UiKind::Label;n.text=std::move(text);n.height=h;n.foreground=color;n.textScale=scale;n.textAlign=align;return n;}
UiNode keyButton(const std::string& key,const std::shared_ptr<CalcState>& state){UiNode n;n.kind=UiKind::Button;n.text=key;n.textScale=3;n.height=0;n.radius=14;n.borderWidth=1;n.textAlign=UiAlign::Center;n.actionKey="calc:"+key;n.background=(key=="/"||key=="*"||key=="-"||key=="+"||key=="=")?0x007dffffu:((key=="D"||key=="C")?0xd9eaffffu:0xf0f0f0ffu);n.foreground=(key=="/"||key=="*"||key=="-"||key=="+"||key=="=")?0xffffffffu:0x17212bffu;n.border=(key=="/"||key=="*"||key=="-"||key=="+"||key=="=")?0x007dffffu:0xd7dce2ffu;n.onActivate=[state,key](UiStateStore& values){applyKey(*state,key);values["calc.expression"]=state->expression;values["calc.result"]=state->result;};return n;}
UiNode makeRow(std::initializer_list<std::string> keys,const std::shared_ptr<CalcState>& state){UiNode row;row.kind=UiKind::Row;row.gap=7;row.height=0;row.align=UiAlign::Stretch;for(const auto& k:keys){UiNode b=keyButton(k,state);row.children.push_back(std::move(b));}return row;}
}
UiNode makeCalcDemoCompatibilityRoot(){
    auto state=std::make_shared<CalcState>();
    UiNode title=label("Distributed Calculator",28,0x17212bffu,2,UiAlign::Start);
    UiNode subtitle=label("Chromo native compatibility surface",16,0x66717dffu,1,UiAlign::Start);
    UiNode header;header.kind=UiKind::Column;header.height=48;header.gap=2;header.children={title,subtitle};

    UiNode expressionCaption=label("EXPRESSION",18,0x71808effu,1);
    UiNode expression=label("",52,0x17212bffu,3,UiAlign::End);expression.textBinding="calc.expression";
    UiNode resultCaption=label("RESULT",18,0x71808effu,1);
    UiNode result=label("",48,0x71808effu,2,UiAlign::End);result.textBinding="calc.result";
    UiNode display;display.kind=UiKind::Column;display.width=205;display.padding=12;display.gap=8;display.background=0xffffffffu;display.radius=12;display.border=1;display.children={expressionCaption,expression,resultCaption,result};

    UiNode keypad;keypad.kind=UiKind::Column;keypad.gap=7;keypad.padding=5;keypad.background=0xffffffffu;keypad.children={
        makeRow({"7","8","9","/","D"},state),
        makeRow({"4","5","6","*","C"},state),
        makeRow({"1","2","3","-","="},state),
        makeRow({"0",".","+"},state)
    };
    // Give the zero key the wider visual footprint used by the source Grid.
    keypad.children.back().children.front().width=130;
    keypad.children.back().children[1].width=64;
    keypad.children.back().children[2].width=64;

    UiNode content;content.kind=UiKind::Row;content.gap=10;content.height=0;content.align=UiAlign::Stretch;content.children={display,keypad};
    UiNode root;root.kind=UiKind::Column;root.padding=10;root.gap=8;root.background=0xf8fafcffu;root.children={header,content};
    return root;
}

int cmdCalcDemoTest(){
    UiRuntime runtime(makeCalcDemoCompatibilityRoot());
    FramebufferSurface surface("CalcDemoTest",640,360);
    if(!surface.valid()||!runtime.mount(640,360)||!runtime.render(surface))return 1;
    auto click=[&](int x,int y){return runtime.dispatchPointer(UiPointerEvent::Down,x,y)&&runtime.dispatchPointer(UiPointerEvent::Up,x,y)&&runtime.render(surface);};
    // Coordinates target the source-derived landscape keypad: 1, +, 2, =.
    const bool one=click(266,242);
    const bool plus=click(475,312);
    const bool two=click(346,242);
    const bool equals=click(586,242);
    const auto& state=runtime.stateStore();
    const auto expression=state.find("calc.expression");
    const auto result=state.find("calc.result");
    const bool calculated=expression!=state.end()&&expression->second=="3"&&result!=state.end()&&result->second.empty();
    const bool clear=click(586,101);
    const auto& after=runtime.stateStore();
    const auto cleared=after.find("calc.expression");
    const bool reset=cleared!=after.end()&&cleared->second.empty();
    std::printf("Chromo Calc Demo source-compatible renderer test\n[UI] landscape screen renders at 640x360: %s\n[Input] remote-style pointer taps reach keypad callbacks: %s\n[Calculator] 1 + 2 = 3: %s\n[Calculator] C clears expression/result: %s\nBoundary: native compatibility implementation; original HAP ArkTS bytecode is not executed\nResult: %s\n",one&&plus&&two&&equals?"PASS":"FAIL",one&&plus&&two&&equals?"PASS":"FAIL",calculated?"PASS":"FAIL",clear&&reset?"PASS":"FAIL",one&&plus&&two&&equals&&calculated&&clear&&reset?"PASS":"FAIL");
    return one&&plus&&two&&equals&&calculated&&clear&&reset?0:1;
}

}
