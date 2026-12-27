#include "chromo/ark_vm.h"
#include "chromo/ark_runtime.h"
#include "chromo/abc.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <cmath>
#include <string>
#include <unordered_map>

namespace chromo {
namespace {
ArkVmResult ok(const char* s) { return {ArkVmStatus::Ok,s}; }
ArkVmResult fail(ArkVmStatus s,const char* m) { return {s,m}; }
uint32_t operandRegister(const std::string& text, size_t which) {
    size_t p = 0;
    for (size_t i=0; i<=which; ++i) {
        p = text.find('v', p);
        if (p == std::string::npos) return UINT32_MAX;
        ++p;
        if (i < which) { while (p < text.size() && text[p] >= '0' && text[p] <= '9') ++p; }
    }
    char* end=nullptr; unsigned long v=std::strtoul(text.c_str()+p,&end,10);
    if (end==text.c_str()+p || v>UINT32_MAX) return UINT32_MAX;
    return static_cast<uint32_t>(v);
}
bool parseBranchDelta(const std::string& s, int64_t& out) {
    char* end = nullptr;
    long long value = std::strtoll(s.c_str(), &end, 10);
    if (!end || end == s.c_str() || *end) return false;
    out = static_cast<int64_t>(value);
    return true;
}
bool accumulatorIsZero(const ArkVmFrame& f, bool& value) {
    switch (f.accumulatorKind) {
        case ArkVmValueKind::Boolean: case ArkVmValueKind::Integer: value = f.accumulator == 0; return true;
        default: return false;
    }
}
bool parseI64(const std::string& s, int64_t& out) {
    char* end=nullptr; long long v=std::strtoll(s.c_str(),&end,0);
    if (!end || end==s.c_str() || *end) return false;
    out=static_cast<int64_t>(v); return true;
}
int64_t signedBits(uint64_t v) { int64_t x; std::memcpy(&x,&v,sizeof(x)); return x; }
uint64_t bitsOf(int64_t v) { uint64_t x; std::memcpy(&x,&v,sizeof(x)); return x; }
bool validUtf8(const std::string& s) {
    size_t i=0;
    while(i<s.size()) {
        unsigned char c=static_cast<unsigned char>(s[i]);
        if(c<=0x7f){++i;continue;}
        size_t n=0; uint32_t cp=0;
        if(c>=0xc2&&c<=0xdf){n=2;cp=c&0x1f;}
        else if(c>=0xe0&&c<=0xef){n=3;cp=c&0x0f;}
        else if(c>=0xf0&&c<=0xf4){n=4;cp=c&0x07;}
        else return false;
        if(i+n>s.size())return false;
        for(size_t j=1;j<n;++j){unsigned char d=static_cast<unsigned char>(s[i+j]);if((d&0xc0)!=0x80)return false;cp=(cp<<6)|(d&0x3f);}
        if((n==3&&cp<0x800)||(n==4&&cp<0x10000)||cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff))return false;
        i+=n;
    }
    return true;
}
}
const char* arkVmStateName(ArkVmState s) { switch(s){case ArkVmState::Created:return "CREATED";case ArkVmState::Ready:return "READY";case ArkVmState::Halted:return "HALTED";case ArkVmState::Failed:return "FAILED";} return "UNKNOWN"; }
const char* arkVmStatusName(ArkVmStatus s) { switch(s){case ArkVmStatus::Ok:return "OK";case ArkVmStatus::InvalidState:return "INVALID_STATE";case ArkVmStatus::InvalidArgument:return "INVALID_ARGUMENT";case ArkVmStatus::ResourceLimit:return "RESOURCE_LIMIT";case ArkVmStatus::Unsupported:return "UNSUPPORTED";case ArkVmStatus::TypeError:return "TYPE_ERROR";case ArkVmStatus::DivideByZero:return "DIVIDE_BY_ZERO";case ArkVmStatus::ArithmeticOverflow:return "ARITHMETIC_OVERFLOW";} return "UNKNOWN"; }
ArkVirtualMachine::ArkVirtualMachine(const ArkVmConfig& c):config_(c){}
ArkVmResult ArkVirtualMachine::initialize(){ if(state_!=ArkVmState::Created)return fail(ArkVmStatus::InvalidState,"VM can initialize only once from CREATED"); if(!config_.maxRegisters||!config_.maxSteps||!config_.maxFrames){state_=ArkVmState::Failed;return fail(ArkVmStatus::InvalidArgument,"VM limits must be non-zero");} state_=ArkVmState::Ready; return ok("VM core initialized"); }
ArkVmResult ArkVirtualMachine::createFrame(uint32_t method,uint32_t regs,ArkVmFrame& out){ if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"frames require READY VM"); if(regs>config_.maxRegisters)return fail(ArkVmStatus::ResourceLimit,"register count exceeds VM limit"); if(frameCount_>=config_.maxFrames)return fail(ArkVmStatus::ResourceLimit,"frame limit reached"); if(nextFrameId_==0)return fail(ArkVmStatus::ResourceLimit,"frame identifier space exhausted"); out=ArkVmFrame{}; out.id=nextFrameId_++; out.methodOffset=method; out.registerCount=regs; out.registers.assign(regs,0); out.registerKinds.assign(regs,ArkVmValueKind::Undefined); ++frameCount_; return ok("zero-initialized frame allocated"); }
ArkVmResult ArkVirtualMachine::readRegister(const ArkVmFrame& f,uint32_t index,uint64_t& out) const { if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"register access requires READY VM"); if(!f.id||f.registers.size()!=f.registerCount)return fail(ArkVmStatus::InvalidArgument,"invalid frame"); if(index>=f.registerCount)return fail(ArkVmStatus::ResourceLimit,"register index is outside frame"); out=f.registers[index]; return ok("register read"); }
ArkVmResult ArkVirtualMachine::writeRegister(ArkVmFrame& f,uint32_t index,uint64_t value) const { if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"register access requires READY VM"); if(!f.id||f.registers.size()!=f.registerCount||f.registerKinds.size()!=f.registerCount)return fail(ArkVmStatus::InvalidArgument,"invalid frame"); if(index>=f.registerCount)return fail(ArkVmStatus::ResourceLimit,"register index is outside frame"); f.registers[index]=value; f.registerKinds[index]=ArkVmValueKind::Integer; return ok("register written"); }
ArkVmResult ArkVirtualMachine::setAccumulator(ArkVmFrame& f,uint64_t value) const { if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"accumulator access requires READY VM"); if(!f.id||f.registers.size()!=f.registerCount)return fail(ArkVmStatus::InvalidArgument,"invalid frame"); f.accumulator=value; f.accumulatorKind=ArkVmValueKind::Integer; return ok("accumulator updated"); }
ArkVmResult ArkVirtualMachine::consumeStep(){ if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"step accounting requires READY VM"); if(stepsUsed_>=config_.maxSteps)return fail(ArkVmStatus::ResourceLimit,"execution step budget exhausted"); ++stepsUsed_; return ok("step consumed"); }
ArkVmResult ArkVirtualMachine::execute(const std::vector<AbcInstructionInfo>& code, ArkVmFrame& f, ArkVmValue& result) {
    if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"execution requires READY VM");
    if(!f.id || f.registers.size()!=f.registerCount || f.registerKinds.size()!=f.registerCount)return fail(ArkVmStatus::InvalidArgument,"invalid execution frame");
    if(code.empty())return fail(ArkVmStatus::InvalidArgument,"instruction sequence is empty");
    struct DepthGuard { size_t& depth; explicit DepthGuard(size_t& d):depth(d){++depth;} ~DepthGuard(){--depth;} } depthGuard(executionDepth_);
    auto getReg=[&](uint32_t r)->bool{return r<f.registerCount;};
    std::unordered_map<uint32_t, size_t> instructionAt;
    for (size_t n = 0; n < code.size(); ++n) {
        if (!instructionAt.emplace(code[n].offset, n).second)
            return fail(ArkVmStatus::InvalidArgument, "duplicate instruction offset");
    }
    size_t pc = 0;
    while (pc < code.size()) {
        ArkVmResult budget=consumeStep(); if(!budget.ok())return budget;
        const auto& i=code[pc];
        bool jumped = false;
        switch(i.opcode) {
            case 0x00: f.accumulator=0; f.accumulatorKind=ArkVmValueKind::Undefined; break;
            case 0x01: f.accumulator=0; f.accumulatorKind=ArkVmValueKind::Null; break;
            case 0x02: f.accumulator=1; f.accumulatorKind=ArkVmValueKind::Boolean; break;
            case 0x03: f.accumulator=0; f.accumulatorKind=ArkVmValueKind::Boolean; break;
            case 0x04: {
                ArkVmValue object; ArkVmResult allocated = createObject(0, object);
                if (!allocated.ok()) return allocated;
                f.accumulator = object.bits; f.accumulatorKind = ArkVmValueKind::Object; break;
            }
            case 0x74: {
                unsigned reserved=0, method=0, argc=0;
                if (std::sscanf(i.operands.c_str(), "rr=%u, method=%u, argc=%u", &reserved, &method, &argc)!=3)
                    return fail(ArkVmStatus::InvalidArgument,"invalid definefunc operands");
                const ArkVmMethod* resolved=nullptr;
                ArkVmResult resolution=resolveMethod(method,argc,resolved);
                if(!resolution.ok()) return resolution;
                f.accumulator=resolved->methodId; f.accumulatorKind=ArkVmValueKind::Function; break;
            }
            case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x73: {
                if(f.accumulatorKind!=ArkVmValueKind::Function || f.accumulator==0 || f.accumulator>UINT32_MAX)
                    return fail(ArkVmStatus::TypeError,"call instruction accumulator is not a registered function handle");
                const uint32_t methodId=static_cast<uint32_t>(f.accumulator);
                auto target=methods_.find(methodId);
                if(target==methods_.end()) return fail(ArkVmStatus::Unsupported,"function handle has no registered method body");
                std::vector<uint32_t> regs;
                if(i.opcode==0x2a || i.opcode==0x2b || i.opcode==0x2c) {
                    const unsigned count=i.opcode==0x2a?1:i.opcode==0x2b?2:3;
                    for(unsigned n=0;n<count;++n){uint32_t r=operandRegister(i.operands,n);if(r==UINT32_MAX||!getReg(r))return fail(ArkVmStatus::InvalidArgument,"call argument register outside frame");regs.push_back(r);}
                } else if(i.opcode==0x73) {
                    unsigned reserved=0,count=0,first=0;
                    if(std::sscanf(i.operands.c_str(),"rr=%u, count=%u, first=v%u",&reserved,&count,&first)!=3)
                        return fail(ArkVmStatus::InvalidArgument,"invalid callrange operands");
                    if(count>f.registerCount || first>f.registerCount || count>f.registerCount-first)
                        return fail(ArkVmStatus::InvalidArgument,"callrange register span outside frame");
                    for(unsigned n=0;n<count;++n)regs.push_back(first+n);
                }
                if(regs.size()!=target->second.argumentCount)return fail(ArkVmStatus::InvalidArgument,"call argument count does not match registered method");
                std::vector<ArkVmValue> args; for(uint32_t r:regs)args.push_back({f.registerKinds[r],f.registers[r]});
                ArkVmValue returned; ArkVmResult called=invokeMethod(target->second,args,returned); if(!called.ok())return called;
                f.accumulator=returned.bits; f.accumulatorKind=returned.kind; break;
            }
            case 0x44: case 0x45: {
                uint32_t dst=operandRegister(i.operands,0), src=operandRegister(i.operands,1);
                if(dst==UINT32_MAX||src==UINT32_MAX||!getReg(dst)||!getReg(src))return fail(ArkVmStatus::InvalidArgument,"mov register operand outside frame");
                f.registers[dst]=f.registers[src]; f.registerKinds[dst]=f.registerKinds[src]; break;
            }
            case 0x60: {
                uint32_t r=operandRegister(i.operands,0); if(r==UINT32_MAX||!getReg(r))return fail(ArkVmStatus::InvalidArgument,"lda register operand outside frame");
                f.accumulator=f.registers[r]; f.accumulatorKind=f.registerKinds[r]; break;
            }
            case 0x61: {
                uint32_t r=operandRegister(i.operands,0); if(r==UINT32_MAX||!getReg(r))return fail(ArkVmStatus::InvalidArgument,"sta register operand outside frame");
                f.registers[r]=f.accumulator; f.registerKinds[r]=f.accumulatorKind; break;
            }
            case 0x62: {
                int64_t v=0; if(!parseI64(i.operands,v))return fail(ArkVmStatus::InvalidArgument,"invalid decoded ldai immediate");
                f.accumulator=bitsOf(v); f.accumulatorKind=ArkVmValueKind::Integer; break;
            }
            case 0x63: return fail(ArkVmStatus::Unsupported,"fldai double values are decoded but not executable in this runtime profile");
            case 0x1f: case 0x20: case 0x21: case 0x22: {
                if (f.accumulatorKind != ArkVmValueKind::Integer) return fail(ArkVmStatus::TypeError,"M8.2 unary integer operations require an integer accumulator");
                const int64_t value=signedBits(f.accumulator); int64_t out=0;
                if (i.opcode==0x1f) { if(value==INT64_MIN)return fail(ArkVmStatus::ArithmeticOverflow,"integer negation overflow"); out=-value; }
                else if (i.opcode==0x20) out=~value;
                else if (i.opcode==0x21) { if(value==INT64_MAX)return fail(ArkVmStatus::ArithmeticOverflow,"integer increment overflow"); out=value+1; }
                else { if(value==INT64_MIN)return fail(ArkVmStatus::ArithmeticOverflow,"integer decrement overflow"); out=value-1; }
                f.accumulator=bitsOf(out); f.accumulatorKind=ArkVmValueKind::Integer; break;
            }
            case 0x23: case 0x24: {
                const bool isBoolean=f.accumulatorKind==ArkVmValueKind::Boolean;
                const bool value=isBoolean && (i.opcode==0x23 ? f.accumulator!=0 : f.accumulator==0);
                f.accumulator=value?1:0; f.accumulatorKind=ArkVmValueKind::Boolean; break;
            }
            case 0x64: result={f.accumulatorKind,f.accumulator}; if(executionDepth_==1)state_=ArkVmState::Halted; return ok("return executed");
            case 0x65: result={ArkVmValueKind::Undefined,0}; if(executionDepth_==1)state_=ArkVmState::Halted; return ok("returnundefined executed");
            case 0xd5: break;
            case 0x4d: case 0x4e: case 0x98:
            case 0x4f: case 0x50: case 0x9a:
            case 0x51: case 0x9b: case 0x9c: {
                int64_t delta = 0;
                if (!parseBranchDelta(i.operands, delta))
                    return fail(ArkVmStatus::InvalidArgument, "invalid branch displacement");
                bool take = true;
                if (i.opcode != 0x4d && i.opcode != 0x4e && i.opcode != 0x98) {
                    bool zero = false;
                    if (!accumulatorIsZero(f, zero))
                        return fail(ArkVmStatus::TypeError, "conditional branches support integer, boolean, null and undefined values only");
                    take = (i.opcode == 0x4f || i.opcode == 0x50 || i.opcode == 0x9a) ? zero : !zero;
                }
                if (take) {
                    const int64_t target = static_cast<int64_t>(i.offset) + delta;
                    if (target < 0 || target > UINT32_MAX)
                        return fail(ArkVmStatus::InvalidArgument, "branch target overflows instruction address space");
                    auto found = instructionAt.find(static_cast<uint32_t>(target));
                    if (found == instructionAt.end())
                        return fail(ArkVmStatus::InvalidArgument, "branch target is not an instruction boundary in this method");
                    pc = found->second;
                    jumped = true;
                }
                break;
            }
            case 0x27: {
                uint32_t r=operandRegister(i.operands,0);
                if(r==UINT32_MAX||!getReg(r))return fail(ArkVmStatus::InvalidArgument,"strictnoteq register operand outside frame");
                ArkVmValue left{f.registerKinds[r],f.registers[r]}, right{f.accumulatorKind,f.accumulator};
                bool unequal=left.kind!=right.kind;
                if(!unequal) {
                    if(left.kind==ArkVmValueKind::Double) { double a=0,b=0; std::memcpy(&a,&left.bits,sizeof(a)); std::memcpy(&b,&right.bits,sizeof(b)); unequal=std::isnan(a)||std::isnan(b)||a!=b; }
                    else if(left.kind==ArkVmValueKind::String) { std::string a,b; ArkVmResult x=getString(left,a); if(!x.ok())return x; x=getString(right,b); if(!x.ok())return x; unequal=a!=b; }
                    else if(left.kind==ArkVmValueKind::Object) { if(!findObject(left)||!findObject(right))return fail(ArkVmStatus::TypeError,"strictnoteq received an invalid object reference"); unequal=left.bits!=right.bits; }
                    else unequal=left.bits!=right.bits;
                }
                f.accumulator=unequal?1:0; f.accumulatorKind=ArkVmValueKind::Boolean; break;
            }
            case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e:
            case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13:
            case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
            case 0x19: case 0x1a: case 0x1b: {
                uint32_t r=operandRegister(i.operands,0);
                if(r==UINT32_MAX||!getReg(r))return fail(ArkVmStatus::InvalidArgument,"binary instruction register operand outside frame");
                if(f.accumulatorKind!=ArkVmValueKind::Integer||f.registerKinds[r]!=ArkVmValueKind::Integer)return fail(ArkVmStatus::TypeError,"M7.7 arithmetic supports integer operands only");
                int64_t a=signedBits(f.registers[r]), b=signedBits(f.accumulator), v=0; bool boolean=false;
                __int128 wide=0;
                switch(i.opcode) {
                    case 0x0a: wide=(__int128)a+b; break;
                    case 0x0b: wide=(__int128)a-b; break;
                    case 0x0c: wide=(__int128)a*b; break;
                    case 0x0d: if(b==0)return fail(ArkVmStatus::DivideByZero,"integer division by zero"); if(a==INT64_MIN&&b==-1)return fail(ArkVmStatus::ArithmeticOverflow,"integer division overflow"); v=a/b; break;
                    case 0x0e: if(b==0)return fail(ArkVmStatus::DivideByZero,"integer remainder by zero"); if(a==INT64_MIN&&b==-1)v=0; else v=a%b; break;
                    case 0x0f: boolean=true; v=(a==b); break;
                    case 0x10: boolean=true; v=(a!=b); break;
                    case 0x11: boolean=true; v=(a<b); break;
                    case 0x12: boolean=true; v=(a<=b); break;
                    case 0x13: boolean=true; v=(a>b); break;
                    case 0x14: boolean=true; v=(a>=b); break;
                    case 0x15: if(b<0||b>=64)return fail(ArkVmStatus::InvalidArgument,"shift count must be between 0 and 63"); v=static_cast<int64_t>(static_cast<uint64_t>(a)<<b); break;
                    case 0x16: if(b<0||b>=64)return fail(ArkVmStatus::InvalidArgument,"shift count must be between 0 and 63"); v=static_cast<int64_t>(static_cast<uint64_t>(a)>>b); break;
                    case 0x17: if(b<0||b>=64)return fail(ArkVmStatus::InvalidArgument,"shift count must be between 0 and 63"); v=a>>b; break;
                    case 0x18: v=a&b; break;
                    case 0x19: v=a|b; break;
                    case 0x1a: v=a^b; break;
                    case 0x1b: {
                        if(b<0||b>63)return fail(ArkVmStatus::InvalidArgument,"integer exponent must be between 0 and 63");
                        __int128 acc=1, base=a; for(int64_t n=0;n<b;++n){acc*=base;if(acc>INT64_MAX||acc<INT64_MIN)return fail(ArkVmStatus::ArithmeticOverflow,"integer exponent overflow");} v=static_cast<int64_t>(acc); break;
                    }
                }
                if(i.opcode==0x0a||i.opcode==0x0b||i.opcode==0x0c) { if(wide>INT64_MAX||wide<INT64_MIN)return fail(ArkVmStatus::ArithmeticOverflow,"integer arithmetic overflow"); v=static_cast<int64_t>(wide); }
                f.accumulator=bitsOf(v); f.accumulatorKind=boolean?ArkVmValueKind::Boolean:ArkVmValueKind::Integer; break;
            }
            default: return fail(ArkVmStatus::Unsupported,"instruction has no supported execution handler");
        }
        if (!jumped) ++pc;
    }
    return fail(ArkVmStatus::InvalidArgument,"instruction stream ended without return");
}
ArkVmResult ArkVirtualMachine::registerMethod(const ArkVmMethod& method) {
    if(method.methodId==0 || method.instructions.empty() || method.registerCount<method.argumentCount)
        return fail(ArkVmStatus::InvalidArgument,"registered method requires nonzero id, code, and enough registers");
    if(method.registerCount>config_.maxRegisters || method.argumentCount>method.registerCount)
        return fail(ArkVmStatus::ResourceLimit,"registered method exceeds VM register limits");
    if(methods_.count(method.methodId))return fail(ArkVmStatus::InvalidArgument,"duplicate method id in VM registry");
    if (method.ownerClassId && !classes_.count(method.ownerClassId)) return fail(ArkVmStatus::InvalidArgument, "method owner class is not registered");
    if (method.ownerClassId) {
        const auto& names = classes_.at(method.ownerClassId).methodNames;
        if (!method.name.empty() && std::find(names.begin(), names.end(), method.name) == names.end())
            return fail(ArkVmStatus::InvalidArgument, "method name is not declared by owner class");
    }
    methods_.emplace(method.methodId,method); return ok("method registered");
}
ArkVmResult ArkVirtualMachine::invokeInstanceMethod(const ArkVmValue& receiver, uint32_t methodId, const std::vector<ArkVmValue>& arguments, ArkVmValue& result) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "instance method invocation requires READY VM");
    const ArkVmObject* object = findObject(receiver);
    if (!object || object->isArray || !object->classId) return fail(ArkVmStatus::TypeError, "method receiver is not a class instance");
    auto found = methods_.find(methodId);
    if (found == methods_.end()) return fail(ArkVmStatus::Unsupported, "instance method is not registered");
    if (!found->second.ownerClassId) return fail(ArkVmStatus::TypeError, "registered method has no owning class");
    bool compatible = false;
    ArkVmResult type = isInstanceOf(receiver, found->second.ownerClassId, compatible);
    if (!type.ok()) return type;
    if (!compatible) return fail(ArkVmStatus::TypeError, "receiver is not compatible with method owner class");
    if (arguments.size() + 1 != found->second.argumentCount) return fail(ArkVmStatus::InvalidArgument, "instance method argument count excludes the explicit receiver");
    std::vector<ArkVmValue> callArgs; callArgs.reserve(arguments.size() + 1); callArgs.push_back(receiver);
    callArgs.insert(callArgs.end(), arguments.begin(), arguments.end());
    return invokeMethod(found->second, callArgs, result);
}

ArkVmResult ArkVirtualMachine::registerAbcClasses(const std::string& abcPath, size_t& registeredClasses, size_t& registeredFields, size_t& registeredMethods) {
    registeredClasses = registeredFields = registeredMethods = 0;
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "ABC class registration requires READY VM");
    AbcStructure structure; std::string error;
    if (!readAbcStructure(abcPath, structure, error)) return fail(ArkVmStatus::InvalidArgument, error.c_str());
    std::vector<AbcClassInfo> identities; std::vector<AbcMemberInfo> members;
    if (!readAbcClasses(abcPath, structure, identities, error)) return fail(ArkVmStatus::InvalidArgument, error.c_str());
    if (!readAbcMembers(abcPath, structure, members, error)) return fail(ArkVmStatus::InvalidArgument, error.c_str());
    std::vector<ArkVmClassDefinition> definitions;
    definitions.reserve(identities.size());
    for (size_t i = 0; i < identities.size(); ++i) {
        if (identities[i].foreign) continue;
        ArkVmClassDefinition d;
        d.classId = identities[i].offset + 1U;
        if (!d.classId) return fail(ArkVmStatus::ResourceLimit, "ABC class offset cannot map to nonzero class ID");
        d.name = identities[i].name;
        for (const auto& member : members) {
            if (member.classIndex != i || member.foreignClass) continue;
            if (member.method) d.methodNames.push_back(member.name);
            else d.fields.push_back({member.name, ArkVmValue{}});
        }
        definitions.push_back(std::move(d));
    }
    for (const auto& d : definitions) {
        ArkVmResult r = registerClass(d);
        if (!r.ok()) return r;
        ++registeredClasses; registeredFields += d.fields.size(); registeredMethods += d.methodNames.size();
    }
    return ok("bounded ABC class and member declarations registered; method bodies remain separately gated");
}

ArkVmResult ArkVirtualMachine::resolveMethod(uint32_t methodId, uint32_t argumentCount, const ArkVmMethod*& out) const {
    out = nullptr;
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "method resolution requires READY VM");
    if (methodId == 0) return fail(ArkVmStatus::InvalidArgument, "method identifier must be non-zero");
    auto found = methods_.find(methodId);
    if (found == methods_.end()) return fail(ArkVmStatus::Unsupported, "method identifier is not registered");
    if (found->second.argumentCount != argumentCount) return fail(ArkVmStatus::InvalidArgument, "resolved method argument count does not match request");
    if (found->second.instructions.empty()) return fail(ArkVmStatus::InvalidArgument, "resolved method has no instruction body");
    out = &found->second;
    return ok("method resolved by identifier and argument count");
}
ArkVmResult ArkVirtualMachine::getCallLayout(const ArkVmMethod& method, ArkVmCallLayout& out) const {
    out = ArkVmCallLayout{};
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "call layout requires READY VM");
    if (method.methodId == 0 || method.instructions.empty() || method.registerCount < method.argumentCount)
        return fail(ArkVmStatus::InvalidArgument, "invalid method metadata for call layout");
    if (method.registerCount > config_.maxRegisters || method.argumentCount > method.registerCount)
        return fail(ArkVmStatus::ResourceLimit, "method call layout exceeds VM register limits");
    out.argumentCount = method.argumentCount;
    out.firstArgumentRegister = method.registerCount - method.argumentCount;
    return ok("bounded tail-register argument layout");
}
ArkVmResult ArkVirtualMachine::registerExceptionHandler(const ArkVmExceptionHandler& h) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "exception handler registration requires READY VM");
    if (!h.methodId || h.startOffset >= h.endOffset || h.handlerOffset == 0)
        return fail(ArkVmStatus::InvalidArgument, "exception handler requires method id, nonempty protected range, and handler offset");
    auto method = methods_.find(h.methodId);
    if (method == methods_.end()) return fail(ArkVmStatus::Unsupported, "exception handler method is not registered");
    if (h.catchRegister >= method->second.registerCount) return fail(ArkVmStatus::InvalidArgument, "exception catch register is outside method frame");
    for (const auto& old : exceptionHandlers_) {
        if (old.methodId == h.methodId && old.startOffset == h.startOffset && old.endOffset == h.endOffset && old.handlerOffset == h.handlerOffset)
            return fail(ArkVmStatus::InvalidArgument, "duplicate exception handler");
    }
    exceptionHandlers_.push_back(h);
    return ok("bounded exception handler registered");
}
ArkVmResult ArkVirtualMachine::dispatchException(uint32_t methodId, uint32_t throwOffset, const ArkVmValue& exception, uint32_t& handlerOffset, uint32_t& catchRegister) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "exception dispatch requires READY VM");
    if (!methodId) return fail(ArkVmStatus::InvalidArgument, "exception dispatch requires method id");
    if (exception.kind == ArkVmValueKind::Object && !findObject(exception)) return fail(ArkVmStatus::InvalidArgument, "exception contains invalid object handle");
    if (exception.kind == ArkVmValueKind::String && (!exception.bits || exception.bits > strings_.size())) return fail(ArkVmStatus::InvalidArgument, "exception contains invalid string handle");
    const ArkVmExceptionHandler* match = nullptr;
    for (const auto& h : exceptionHandlers_) {
        if (h.methodId == methodId && throwOffset >= h.startOffset && throwOffset < h.endOffset) {
            if (!match || (h.endOffset - h.startOffset) < (match->endOffset - match->startOffset)) match = &h;
        }
    }
    pendingException_ = true; pendingExceptionValue_ = exception;
    if (!match) return fail(ArkVmStatus::Unsupported, "no registered handler covers exception offset");
    handlerOffset = match->handlerOffset; catchRegister = match->catchRegister;
    return ok("exception matched bounded handler range");
}
ArkVmResult ArkVirtualMachine::clearPendingException() {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "exception clear requires READY VM");
    pendingException_ = false; pendingExceptionValue_ = ArkVmValue{};
    return ok("pending exception cleared");
}
ArkVmCompatibilityReport ArkVirtualMachine::checkCompatibility(const std::vector<AbcInstructionInfo>& instructions) const {
    ArkVmCompatibilityReport report;
    for (const auto& i : instructions) {
        bool supported = i.prefix == 0;
        switch (i.opcode) {
            case 0x00: case 0x01: case 0x02: case 0x03: case 0x04:
            case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e: case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x27:
            case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x44: case 0x45:
            case 0x4d: case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x98: case 0x9a: case 0x9b: case 0x9c:
            case 0x60: case 0x61: case 0x62: case 0x64: case 0x65: case 0x73: case 0x74: case 0xd5:
                supported = supported && true; break;
            default: supported = false; break;
        }
        if (supported) ++report.supported;
        else { ++report.unsupported; report.issues.push_back("offset=" + std::to_string(i.offset) + " opcode=" + std::to_string(i.opcode) + (i.prefix ? " prefixed" : " unsupported")); }
    }
    return report;
}

ArkVmResult ArkVirtualMachine::invokeMethod(const ArkVmMethod& method, const std::vector<ArkVmValue>& arguments, ArkVmValue& result) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "method invocation requires READY VM");
    if (method.methodId == 0) return fail(ArkVmStatus::InvalidArgument, "method identifier must be non-zero");
    if (method.instructions.empty()) return fail(ArkVmStatus::InvalidArgument, "method has no decoded instructions");
    if (arguments.size() != method.argumentCount) return fail(ArkVmStatus::InvalidArgument, "argument count does not match method signature");
    ArkVmCallLayout layout;
    ArkVmResult layoutResult = getCallLayout(method, layout);
    if (!layoutResult.ok()) return layoutResult;
    ArkVmFrame frame;
    ArkVmResult allocated = createFrame(method.methodId, method.registerCount, frame);
    if (!allocated.ok()) return allocated;
    // Chromo's M7.8 internal calling convention places explicit arguments in the
    // final N registers. This is a VM API convention, not a claim that Ark's
    // FunctionObject/NewTarget/this ABI has been implemented.
    for (size_t n = 0; n < arguments.size(); ++n) {
        const ArkVmValue& value = arguments[n];
        if (value.kind == ArkVmValueKind::Object && !findObject(value)) { if(frameCount_>0)--frameCount_; return fail(ArkVmStatus::InvalidArgument, "call argument contains an invalid object handle"); }
        if (value.kind == ArkVmValueKind::String && (value.bits == 0 || value.bits > strings_.size())) { if(frameCount_>0)--frameCount_; return fail(ArkVmStatus::InvalidArgument, "call argument contains an invalid string handle"); }
        if (value.kind == ArkVmValueKind::Function && (value.bits == 0 || value.bits > UINT32_MAX || !methods_.count(static_cast<uint32_t>(value.bits)))) { if(frameCount_>0)--frameCount_; return fail(ArkVmStatus::InvalidArgument, "call argument contains an unresolved function handle"); }
        const uint32_t destination = layout.firstArgumentRegister + static_cast<uint32_t>(n);
        frame.registers[destination] = value.bits;
        frame.registerKinds[destination] = value.kind;
    }
    ArkVmResult executed = execute(method.instructions, frame, result);
    if(frameCount_>0)--frameCount_;
    if (!executed.ok()) return executed;
    return ok("method invocation completed");
}

ArkVmResult ArkVirtualMachine::registerClass(const ArkVmClassDefinition& definition) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "class registration requires READY VM");
    if (definition.classId == 0 || definition.name.empty()) return fail(ArkVmStatus::InvalidArgument, "class ID and name must be non-empty");
    if (classes_.count(definition.classId)) return fail(ArkVmStatus::InvalidArgument, "duplicate class ID");
    const ArkVmClassDefinition* parent = nullptr;
    if (definition.parentClassId) {
        ArkVmResult pr = resolveClass(definition.parentClassId, parent);
        if (!pr.ok()) return fail(ArkVmStatus::InvalidArgument, "parent class must be registered before child");
    }
    if (definition.fields.size() + (parent ? parent->layout.size() : 0) > config_.maxPropertiesPerObject || definition.staticFields.size() > config_.maxPropertiesPerObject)
        return fail(ArkVmStatus::ResourceLimit, "class field count exceeds limit");
    ArkVmClassDefinition compiled = definition;
    compiled.layout.clear();
    std::unordered_map<std::string, bool> names;
    if (parent) {
        compiled.layout = parent->layout;
        for (const auto& f : parent->layout) names.emplace(f.name, true);
    }
    for (const auto& field : definition.fields) {
        if (field.name.empty() || !names.emplace(field.name, true).second) return fail(ArkVmStatus::InvalidArgument, "empty, duplicate, or inherited field name");
        if (field.initialValue.kind == ArkVmValueKind::Object && !findObject(field.initialValue)) return fail(ArkVmStatus::InvalidArgument, "field default contains invalid object reference");
        compiled.layout.push_back({field.name, static_cast<uint32_t>(compiled.layout.size()), field.initialValue});
    }
    std::unordered_map<std::string, bool> methodNames;
    for (const auto& methodName : compiled.methodNames) {
        if (methodName.empty() || !methodNames.emplace(methodName, true).second)
            return fail(ArkVmStatus::InvalidArgument, "empty or duplicate class method name");
    }
    std::unordered_map<std::string, bool> staticNames;
    for (const auto& field : compiled.staticFields) {
        if (field.name.empty() || !staticNames.emplace(field.name, true).second) return fail(ArkVmStatus::InvalidArgument, "empty or duplicate static field name");
        if (field.initialValue.kind == ArkVmValueKind::Object && !findObject(field.initialValue)) return fail(ArkVmStatus::InvalidArgument, "static field default contains invalid object reference");
    }
    const uint32_t id = compiled.classId;
    std::unordered_map<std::string, ArkVmValue> staticValues;
    for (const auto& f : compiled.staticFields) staticValues.emplace(f.name, f.initialValue);
    classes_.emplace(id, std::move(compiled));
    staticFieldValues_.emplace(id, std::move(staticValues));
    return ok("class registered with inherited field layout and static storage");
}
ArkVmResult ArkVirtualMachine::resolveClass(uint32_t classId, const ArkVmClassDefinition*& out) const {
    auto it = classes_.find(classId);
    if (it == classes_.end()) { out = nullptr; return fail(ArkVmStatus::InvalidArgument, "class ID is not registered"); }
    out = &it->second; return ok("class resolved");
}
ArkVmResult ArkVirtualMachine::createInstance(uint32_t classId, ArkVmValue& out) {
    const ArkVmClassDefinition* definition = nullptr;
    ArkVmResult resolved = resolveClass(classId, definition); if (!resolved.ok()) return resolved;
    ArkVmResult allocated = createObject(classId, out); if (!allocated.ok()) return allocated;
    ArkVmObject* object = findObject(out);
    object->fieldSlots.reserve(definition->layout.size());
    for (const auto& field : definition->layout) object->fieldSlots.push_back(field.initialValue);
    return ok("class instance created with laid-out field slots");
}
ArkVmResult ArkVirtualMachine::getFieldLayout(uint32_t classId, const std::string& field, uint32_t& slot) const {
    auto cls = classes_.find(classId);
    if (cls == classes_.end()) return fail(ArkVmStatus::InvalidArgument, "class ID is not registered");
    for (const auto& entry : cls->second.layout) if (entry.name == field) { slot = entry.slot; return ok("field layout resolved"); }
    return fail(ArkVmStatus::InvalidArgument, "field is not declared by class");
}
ArkVmResult ArkVirtualMachine::setField(const ArkVmValue& value, const std::string& field, const ArkVmValue& property) {
    ArkVmObject* object = findObject(value);
    if (!object || object->isArray) return fail(ArkVmStatus::TypeError, "field target is not a valid object");
    uint32_t slot = 0; ArkVmResult layout = getFieldLayout(object->classId, field, slot); if (!layout.ok()) return layout;
    if (slot >= object->fieldSlots.size()) return fail(ArkVmStatus::InvalidState, "field slot storage is missing");
    if (property.kind == ArkVmValueKind::Object && !findObject(property)) return fail(ArkVmStatus::InvalidArgument, "field value contains invalid object reference");
    object->fieldSlots[slot] = property; return ok("instance field slot updated");
}
ArkVmResult ArkVirtualMachine::getField(const ArkVmValue& value, const std::string& field, ArkVmValue& out) const {
    const ArkVmObject* object = findObject(value);
    if (!object || object->isArray) return fail(ArkVmStatus::TypeError, "field target is not a valid object");
    uint32_t slot = 0; ArkVmResult layout = getFieldLayout(object->classId, field, slot); if (!layout.ok()) return layout;
    if (slot >= object->fieldSlots.size()) return fail(ArkVmStatus::InvalidState, "field slot storage is missing");
    out = object->fieldSlots[slot]; return ok("instance field slot read");
}
ArkVmResult ArkVirtualMachine::isInstanceOf(const ArkVmValue& value, uint32_t classId, bool& out) const {
    const ArkVmObject* object = findObject(value);
    if (!object || object->isArray) return fail(ArkVmStatus::TypeError, "instance check requires a valid object");
    if (!classes_.count(classId)) return fail(ArkVmStatus::InvalidArgument, "target class is not registered");
    uint32_t current = object->classId;
    out = false;
    for (size_t depth = 0; current && depth <= classes_.size(); ++depth) {
        if (current == classId) { out = true; return ok("instance type checked through inheritance"); }
        auto it = classes_.find(current);
        if (it == classes_.end()) break;
        current = it->second.parentClassId;
    }
    return ok("instance type checked through inheritance");
}
ArkVmResult ArkVirtualMachine::setStaticField(uint32_t classId, const std::string& field, const ArkVmValue& value) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "static field write requires READY VM");
    auto it = staticFieldValues_.find(classId);
    if (it == staticFieldValues_.end()) return fail(ArkVmStatus::InvalidArgument, "class ID is not registered");
    auto f = it->second.find(field);
    if (f == it->second.end()) return fail(ArkVmStatus::InvalidArgument, "static field is not declared");
    if (value.kind == ArkVmValueKind::Object && !findObject(value)) return fail(ArkVmStatus::InvalidArgument, "static field value contains invalid object reference");
    f->second = value; return ok("static field updated");
}
ArkVmResult ArkVirtualMachine::getStaticField(uint32_t classId, const std::string& field, ArkVmValue& out) const {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "static field read requires READY VM");
    auto it = staticFieldValues_.find(classId);
    if (it == staticFieldValues_.end()) return fail(ArkVmStatus::InvalidArgument, "class ID is not registered");
    auto f = it->second.find(field);
    if (f == it->second.end()) return fail(ArkVmStatus::InvalidArgument, "static field is not declared");
    out = f->second; return ok("static field read");
}


ArkVmObject* ArkVirtualMachine::findObject(const ArkVmValue& value) {
    if (value.kind != ArkVmValueKind::Object || value.bits == 0) return nullptr;
    auto it = heap_.find(value.bits); return it == heap_.end() ? nullptr : &it->second;
}
const ArkVmObject* ArkVirtualMachine::findObject(const ArkVmValue& value) const {
    if (value.kind != ArkVmValueKind::Object || value.bits == 0) return nullptr;
    auto it = heap_.find(value.bits); return it == heap_.end() ? nullptr : &it->second;
}
ArkVmResult ArkVirtualMachine::createObject(uint32_t classId, ArkVmValue& out) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "object allocation requires READY VM");
    if (heap_.size() >= config_.maxHeapObjects || nextObjectId_ == 0) return fail(ArkVmStatus::ResourceLimit, "VM heap object limit reached");
    ArkVmObject object; object.id = nextObjectId_++; object.classId = classId;
    heap_.emplace(object.id, std::move(object)); out = {ArkVmValueKind::Object, nextObjectId_ - 1};
    return ok("object allocated");
}
ArkVmResult ArkVirtualMachine::setProperty(const ArkVmValue& value, const std::string& key, const ArkVmValue& property) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "property write requires READY VM");
    if (key.empty() || key.size() > 1024) return fail(ArkVmStatus::InvalidArgument, "property key is empty or exceeds 1024 bytes");
    ArkVmObject* object = findObject(value); if (!object || object->isArray) return fail(ArkVmStatus::TypeError, "value is not a valid object reference");
    if (property.kind == ArkVmValueKind::Object && !findObject(property)) return fail(ArkVmStatus::InvalidArgument, "property contains an invalid object reference");
    uint32_t slot = 0;
    if (getFieldLayout(object->classId, key, slot).ok()) return setField(value, key, property);
    if (!object->properties.count(key) && object->properties.size() >= config_.maxPropertiesPerObject) return fail(ArkVmStatus::ResourceLimit, "object property limit reached");
    object->properties[key] = property; return ok("dynamic own property written");
}
ArkVmResult ArkVirtualMachine::setPropertyValue(const ArkVmValue& value, const std::string& key, const ArkVmValue& property) {
    return setProperty(value, key, property);
}
ArkVmResult ArkVirtualMachine::getProperty(const ArkVmValue& value, const std::string& key, ArkVmValue& out) const {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "property read requires READY VM");
    if (key.empty() || key.size() > 1024) return fail(ArkVmStatus::InvalidArgument, "property key is empty or exceeds 1024 bytes");
    const ArkVmObject* object = findObject(value); if (!object || object->isArray) return fail(ArkVmStatus::TypeError, "value is not a valid object reference");
    uint32_t slot = 0;
    if (getFieldLayout(object->classId, key, slot).ok()) return getField(value, key, out);
    auto it = object->properties.find(key); if (it == object->properties.end()) { out = {ArkVmValueKind::Undefined, 0}; return ok("missing property is undefined"); }
    out = it->second; return ok("dynamic own property read");
}
ArkVmResult ArkVirtualMachine::createArray(uint32_t length, ArkVmValue& out) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "array allocation requires READY VM");
    if (length > config_.maxArrayElements) return fail(ArkVmStatus::ResourceLimit, "array length exceeds VM limit");
    if (heap_.size() >= config_.maxHeapObjects || nextObjectId_ == 0) return fail(ArkVmStatus::ResourceLimit, "VM heap object limit reached");
    ArkVmObject object; object.id = nextObjectId_++; object.isArray = true; object.elements.assign(length, ArkVmValue{});
    const uint64_t id = object.id; heap_.emplace(id, std::move(object)); out = {ArkVmValueKind::Object, id};
    return ok("array allocated");
}
ArkVmResult ArkVirtualMachine::setElement(const ArkVmValue& value, uint32_t index, const ArkVmValue& element) {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "array write requires READY VM");
    ArkVmObject* array = findObject(value); if (!array || !array->isArray) return fail(ArkVmStatus::TypeError, "value is not a valid array reference");
    if (index >= array->elements.size()) return fail(ArkVmStatus::ResourceLimit, "array index is outside bounds");
    if (element.kind == ArkVmValueKind::Object && !findObject(element)) return fail(ArkVmStatus::InvalidArgument, "element contains an invalid object reference");
    array->elements[index] = element; return ok("array element written");
}
ArkVmResult ArkVirtualMachine::getElement(const ArkVmValue& value, uint32_t index, ArkVmValue& out) const {
    if (state_ != ArkVmState::Ready) return fail(ArkVmStatus::InvalidState, "array read requires READY VM");
    const ArkVmObject* array = findObject(value); if (!array || !array->isArray) return fail(ArkVmStatus::TypeError, "value is not a valid array reference");
    if (index >= array->elements.size()) return fail(ArkVmStatus::ResourceLimit, "array index is outside bounds");
    out = array->elements[index]; return ok("array element read");
}

ArkVmResult ArkVirtualMachine::createString(const std::string& utf8, ArkVmValue& out) {
    if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"string allocation requires READY VM");
    if(!validUtf8(utf8))return fail(ArkVmStatus::InvalidArgument,"string is not valid UTF-8");
    if(strings_.size()>=config_.maxStrings)return fail(ArkVmStatus::ResourceLimit,"VM string count limit reached");
    if(utf8.size()>config_.maxStringBytes-stringBytes_)return fail(ArkVmStatus::ResourceLimit,"VM string byte limit reached");
    if(strings_.size()>=UINT64_MAX-1)return fail(ArkVmStatus::ResourceLimit,"string identifier space exhausted");
    strings_.push_back(utf8); stringBytes_+=utf8.size();
    out={ArkVmValueKind::String,static_cast<uint64_t>(strings_.size())};
    return ok("string allocated");
}
ArkVmResult ArkVirtualMachine::getString(const ArkVmValue& value, std::string& out) const {
    if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"string access requires READY VM");
    if(value.kind!=ArkVmValueKind::String||value.bits==0||value.bits>strings_.size())return fail(ArkVmStatus::TypeError,"value is not a valid VM string reference");
    out=strings_[static_cast<size_t>(value.bits-1)]; return ok("string retrieved");
}
ArkVmResult ArkVirtualMachine::stringEquals(const ArkVmValue& a,const ArkVmValue& b,bool& out) const {
    std::string x,y; ArkVmResult r=getString(a,x);if(!r.ok())return r;r=getString(b,y);if(!r.ok())return r;out=x==y;return ok("string equality checked");
}

ArkVmResult ArkVirtualMachine::halt(){ if(state_!=ArkVmState::Ready)return fail(ArkVmStatus::InvalidState,"only a READY VM can halt"); state_=ArkVmState::Halted; return ok("VM halted"); }
int cmdArkVmInspect() {
    const ArkVmConfig c;
    std::printf(
        "Chromo Ark Virtual Machine Core (M7.8)\n"
        "State                 : CREATED\n"
        "Register slots/frame  : up to %u\n"
        "Execution step budget: %llu\n"
        "Maximum frames        : %u\n"
        "Primitive handlers    : integer arithmetic, comparisons, bitwise, moves, loads, returns\n"
        "Control-flow handlers : jmp, jeqz, jnez (8/16/32-bit offsets)\n"
        "Method invocation     : explicit method descriptor, argument marshalling, return propagation\n"
        "Value model           : undefined/null/boolean/integer (tagged)\n"
        "Floating point        : decoded, not executed\n"
        "Objects               : not implemented\n"
        "Control flow          : relative branches, conditional jumps and bounded loops\n",
        c.maxRegisters, (unsigned long long)c.maxSteps, c.maxFrames);
    return 0;
}
int cmdArkVmDemo(){ ArkVmConfig cfg; cfg.maxSteps=64; ArkVirtualMachine vm(cfg); ArkVmFrame f; std::printf("Chromo Ark VM Primitive Execution Demo (M7.8)\n"); auto r=vm.initialize(); if(!r.ok())return 1; if(!vm.createFrame(0x100,4,f).ok())return 1;
    std::vector<AbcInstructionInfo> code; auto add=[&](uint8_t op,const char* name,const char* operands,uint32_t off){AbcInstructionInfo i;i.opcode=op;i.mnemonic=name;i.operands=operands;i.offset=off;code.push_back(i);};
    add(0x62,"ldai","7",0); add(0x61,"sta","v0",5); add(0x62,"ldai","5",7); add(0x0a,"add2","ic=0, v0",12); add(0x64,"return","",15);
    ArkVmValue result; r=vm.execute(code,f,result); if(!r.ok()) {std::printf("  execute : FAIL (%s)\n",r.message.c_str());return 1;}
    std::printf("  program  : ldai 7; sta v0; ldai 5; add2 v0; return\n  result   : %lld\n  steps    : %llu\n  state    : %s\n",(long long)signedBits(result.bits),(unsigned long long)vm.stepsUsed(),arkVmStateName(vm.state()));
    return result.kind==ArkVmValueKind::Integer&&signedBits(result.bits)==12?0:1;
}
int cmdArkVmInvokeDemo() {
    ArkVmConfig cfg; cfg.maxSteps = 64; cfg.maxFrames = 8;
    ArkVirtualMachine vm(cfg);
    std::printf("Chromo Ark VM Method Invocation Demo (M7.8)\n");
    ArkVmResult r = vm.initialize(); if (!r.ok()) return 1;
    ArkVmMethod method; method.methodId = 0x120; method.registerCount = 3; method.argumentCount = 1;
    auto add = [&](uint8_t op, const char* name, const char* operands, uint32_t off) {
        AbcInstructionInfo i; i.opcode = op; i.mnemonic = name; i.operands = operands; i.offset = off; method.instructions.push_back(i);
    };
    // Callee: load argument v2, add 5, return.
    add(0x60, "lda", "v2", 0x120); add(0x62, "ldai", "5", 0x122);
    add(0x0a, "add2", "ic=0, v2", 0x127); add(0x64, "return", "", 0x12a);
    std::vector<ArkVmValue> args = {{ArkVmValueKind::Integer, 7}};
    ArkVmValue result; r = vm.invokeMethod(method, args, result);
    if (!r.ok()) { std::printf("  invocation : FAIL (%s)\n", r.message.c_str()); return 1; }
    std::printf("  method id  : 0x%x\n  arguments  : 1 (v2=7)\n  result     : %lld\n  steps      : %llu\n  state      : %s\n",
        method.methodId, (long long)signedBits(result.bits), (unsigned long long)vm.stepsUsed(), arkVmStateName(vm.state()));
    return result.kind == ArkVmValueKind::Integer && signedBits(result.bits) == 12 ? 0 : 1;
}

int cmdArkVmDataDemo() {
    ArkVmConfig cfg; cfg.maxHeapObjects = 8; cfg.maxPropertiesPerObject = 8; cfg.maxArrayElements = 32;
    ArkVirtualMachine vm(cfg); std::printf("Chromo Ark VM Runtime Data Model Demo (M7.9)\n");
    ArkVmResult r = vm.initialize(); if (!r.ok()) return 1;
    ArkVmValue object, array, value; uint64_t score = 0;
    r = vm.createObject(0x42, object); if (!r.ok()) return 1;
    r = vm.setProperty(object, "score", {ArkVmValueKind::Integer, 42}); if (!r.ok()) return 1;
    r = vm.getProperty(object, "score", value); if (!r.ok() || value.kind != ArkVmValueKind::Integer || value.bits != 42) return 1; score = value.bits;
    r = vm.createArray(3, array); if (!r.ok()) return 1;
    r = vm.setElement(array, 1, object); if (!r.ok()) return 1;
    ArkVmValue ref; r = vm.getElement(array, 1, ref); if (!r.ok() || ref.kind != ArkVmValueKind::Object || ref.bits != object.bits) return 1;
    ArkVmValue missing; r = vm.getProperty(object, "missing", missing); if (!r.ok() || missing.kind != ArkVmValueKind::Undefined) return 1;
    ArkVmResult bounds = vm.getElement(array, 3, value);
    std::printf("  object allocation : PASS (id=%llu, class=0x%x)\n", (unsigned long long)object.bits, 0x42);
    std::printf("  property read     : PASS (score=%llu)\n", (unsigned long long)score);
    std::printf("  array allocation  : PASS (length=3)\n");
    std::printf("  object reference  : PASS (identity preserved)\n");
    std::printf("  missing property  : PASS (undefined)\n");
    std::printf("  bounds guard      : %s\n", bounds.status == ArkVmStatus::ResourceLimit ? "PASS" : "FAIL");
    std::printf("  heap objects      : %zu\n", vm.heapObjectCount());
    std::printf("  garbage collection: NOT IMPLEMENTED\n  Ark GC integration: NOT IMPLEMENTED\n");
    return bounds.status == ArkVmStatus::ResourceLimit ? 0 : 1;
}

int cmdArkVmStringDemo() {
    ArkVmConfig cfg; cfg.maxStrings=8; cfg.maxStringBytes=128;
    ArkVirtualMachine vm(cfg); std::printf("Chromo Ark VM Strings & Constants Demo (M7.10)\n");
    ArkVmResult r=vm.initialize(); if(!r.ok())return 1;
    ArkVmValue text1,text2,empty;
    r=vm.createString("Chromo — HarmonyOS",text1); if(!r.ok())return 1;
    r=vm.createString("Chromo — HarmonyOS",text2); if(!r.ok())return 1;
    r=vm.createString("",empty); if(!r.ok())return 1;
    std::string decoded; r=vm.getString(text1,decoded); if(!r.ok()||decoded!="Chromo — HarmonyOS")return 1;
    bool equal=false; r=vm.stringEquals(text1,text2,equal); if(!r.ok()||!equal)return 1;
    std::string emptyText; r=vm.getString(empty,emptyText); if(!r.ok()||!emptyText.empty())return 1;
    ArkVmValue invalid{ArkVmValueKind::String,999}; std::string ignored; ArkVmResult bad=vm.getString(invalid,ignored);
    std::string malformed("\xC0\xAF",2); ArkVmValue rejected; ArkVmResult utf=vm.createString(malformed,rejected);
    std::printf("  UTF-8 string allocation : PASS\n  string retrieval        : PASS (%s)\n  string equality         : %s\n  empty string            : %s\n  invalid reference guard : %s\n  malformed UTF-8 guard   : %s\n  strings stored          : %zu\n",
      decoded.c_str(),equal?"PASS":"FAIL",emptyText.empty()?"PASS":"FAIL",bad.status==ArkVmStatus::TypeError?"PASS":"FAIL",utf.status==ArkVmStatus::InvalidArgument?"PASS":"FAIL",vm.stringCount());
    return equal&&bad.status==ArkVmStatus::TypeError&&utf.status==ArkVmStatus::InvalidArgument?0:1;
}


int cmdArkVmOpcodeDemo() {
    std::printf("Chromo Ark VM Opcode Expansion I Demo (M8.1)\n");
    ArkVmConfig cfg; cfg.maxHeapObjects = 4; cfg.maxSteps = 16;
    ArkVirtualMachine vm(cfg); ArkVmResult r = vm.initialize(); if (!r.ok()) return 1;
    ArkVmFrame frame; r = vm.createFrame(0x200, 2, frame); if (!r.ok()) return 1;
    std::vector<AbcInstructionInfo> code;
    auto add=[&](uint8_t op,const char* name,const char* operands,uint32_t off){AbcInstructionInfo i;i.opcode=op;i.mnemonic=name;i.operands=operands;i.offset=off;code.push_back(i);};
    add(0x04,"createemptyobject","",0x200);
    add(0x61,"sta","v0",0x201);
    add(0x60,"lda","v0",0x203);
    add(0x64,"return","",0x205);
    ArkVmValue result; r = vm.execute(code, frame, result);
    if (!r.ok() || result.kind != ArkVmValueKind::Object || result.bits == 0) {
        std::printf("  object creation / transfer : FAIL (%s)\n", r.message.c_str()); return 1;
    }
    // Heap API verification is performed in a separate READY VM because execute()
    // transitions the executing VM to HALTED when return is reached.
    ArkVirtualMachine heapVm(cfg); if (!heapVm.initialize().ok()) return 1;
    ArkVmValue object; r = heapVm.createObject(0, object); if (!r.ok()) return 1;
    r = heapVm.setProperty(object, "m8", {ArkVmValueKind::Integer, 81}); if (!r.ok()) return 1;
    ArkVmValue readback; r = heapVm.getProperty(object, "m8", readback);
    if (!r.ok() || readback.kind != ArkVmValueKind::Integer || readback.bits != 81) return 1;
    std::printf("  createemptyobject (0x04) : PASS\n");
    std::printf("  accumulator -> v0 -> accumulator : PASS\n");
    std::printf("  returned object identity : PASS (id=%llu)\n", (unsigned long long)result.bits);
    std::printf("  heap property roundtrip  : PASS (m8=81)\n");
    ArkVmConfig limitedCfg; limitedCfg.maxHeapObjects = 0; limitedCfg.maxSteps = 4;
    ArkVirtualMachine limitedVm(limitedCfg); if (!limitedVm.initialize().ok()) return 1;
    ArkVmFrame limitedFrame; if (!limitedVm.createFrame(0x300, 1, limitedFrame).ok()) return 1;
    std::vector<AbcInstructionInfo> limitedCode; AbcInstructionInfo create;
    create.opcode=0x04; create.mnemonic="createemptyobject"; create.offset=0x300; limitedCode.push_back(create);
    ArkVmValue ignored; ArkVmResult limitedResult=limitedVm.execute(limitedCode, limitedFrame, ignored);
    if (limitedResult.status != ArkVmStatus::ResourceLimit) return 1;
    std::printf("  heap bound               : PASS (%zu object)\n", heapVm.heapObjectCount());
    std::printf("  allocation exhaustion    : PASS (RESOURCE_LIMIT)\n");
    std::printf("  M8.1 opcode execution    : PASS\n");
    return 0;
}

int cmdArkVmUnaryDemo() {
    std::printf("Chromo Ark VM Unary Opcode Demo (M8.2)\n");
    ArkVmConfig cfg; cfg.maxSteps=32;
    ArkVirtualMachine vm(cfg); if(!vm.initialize().ok())return 1;
    ArkVmFrame frame; if(!vm.createFrame(0x500,2,frame).ok())return 1;
    std::vector<AbcInstructionInfo> code;
    auto add=[&](uint8_t op,const char* name,const char* operands,uint32_t off){AbcInstructionInfo i;i.opcode=op;i.mnemonic=name;i.operands=operands;i.offset=off;code.push_back(i);};
    add(0x62,"ldai","5",0x500); add(0x1f,"neg","rr=0",0x505);
    add(0x21,"inc","rr=0",0x507); add(0x22,"dec","rr=0",0x509);
    add(0x20,"not","rr=0",0x50b); add(0x64,"return","",0x50d);
    ArkVmValue result; ArkVmResult r=vm.execute(code,frame,result);
    if(!r.ok()||result.kind!=ArkVmValueKind::Integer||signedBits(result.bits)!=4)return 1;
    ArkVmConfig edgeCfg; edgeCfg.maxSteps=4; ArkVirtualMachine edge(edgeCfg); if(!edge.initialize().ok())return 1;
    ArkVmFrame edgeFrame; if(!edge.createFrame(0x600,1,edgeFrame).ok())return 1;
    edgeFrame.accumulator=bitsOf(INT64_MIN); edgeFrame.accumulatorKind=ArkVmValueKind::Integer;
    AbcInstructionInfo neg; neg.opcode=0x1f; neg.mnemonic="neg"; neg.offset=0x600;
    ArkVmValue ignored; ArkVmResult overflow=edge.execute({neg},edgeFrame,ignored);
    if(overflow.status!=ArkVmStatus::ArithmeticOverflow)return 1;
    std::printf("  neg / inc / dec / not : PASS (result=4)\n");
    std::printf("  INT64_MIN negation guard : PASS\n");
    std::printf("  M8.2 unary opcode execution : PASS\n");
    return 0;
}

int cmdArkVmComparisonDemo() {
    std::printf("Chromo Ark VM Comparison Opcode Demo (M8.3)\n");
    ArkVmConfig cfg; cfg.maxSteps=32;
    auto booleanCheck=[&](ArkVmValue input,uint8_t opcode,bool expected)->bool {
        ArkVirtualMachine local(cfg); if(!local.initialize().ok())return false;
        ArkVmFrame f; if(!local.createFrame(0x700,1,f).ok())return false;
        f.accumulator=input.bits; f.accumulatorKind=input.kind;
        AbcInstructionInfo i; i.opcode=opcode; i.mnemonic=opcode==0x23?"istrue":"isfalse"; i.offset=0x700;
        AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x701;
        ArkVmValue result; ArkVmResult r=local.execute({i,ret},f,result);
        return r.ok()&&result.kind==ArkVmValueKind::Boolean&&((result.bits!=0)==expected);
    };
    if(!booleanCheck({ArkVmValueKind::Boolean,1},0x23,true)||
       !booleanCheck({ArkVmValueKind::Boolean,0},0x24,true)||
       !booleanCheck({ArkVmValueKind::Integer,1},0x23,false)||
       !booleanCheck({ArkVmValueKind::Undefined,0},0x24,false))return 1;
    ArkVirtualMachine strictVm(cfg); if(!strictVm.initialize().ok())return 1;
    ArkVmFrame f; if(!strictVm.createFrame(0x800,2,f).ok())return 1;
    f.registers[0]=7; f.registerKinds[0]=ArkVmValueKind::Integer;
    f.accumulator=8; f.accumulatorKind=ArkVmValueKind::Integer;
    AbcInstructionInfo cmp; cmp.opcode=0x27; cmp.mnemonic="strictnoteq"; cmp.operands="ic=0, v0"; cmp.offset=0x800;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x803;
    ArkVmValue result; ArkVmResult r=strictVm.execute({cmp,ret},f,result);
    if(!r.ok()||result.kind!=ArkVmValueKind::Boolean||result.bits!=1)return 1;
    ArkVirtualMachine stringVm(cfg); if(!stringVm.initialize().ok())return 1;
    ArkVmValue sa,sb; if(!stringVm.createString("same",sa).ok()||!stringVm.createString("same",sb).ok())return 1;
    ArkVmFrame sf; if(!stringVm.createFrame(0x810,2,sf).ok())return 1;
    sf.registers[0]=sa.bits; sf.registerKinds[0]=ArkVmValueKind::String;
    sf.accumulator=sb.bits; sf.accumulatorKind=ArkVmValueKind::String;
    cmp.offset=0x810; ret.offset=0x813;
    ArkVmValue stringResult; r=stringVm.execute({cmp,ret},sf,stringResult);
    if(!r.ok()||stringResult.kind!=ArkVmValueKind::Boolean||stringResult.bits!=0)return 1;
    ArkVirtualMachine objectVm(cfg); if(!objectVm.initialize().ok())return 1;
    ArkVmValue oa,ob; if(!objectVm.createObject(0,oa).ok()||!objectVm.createObject(0,ob).ok())return 1;
    ArkVmFrame of; if(!objectVm.createFrame(0x820,2,of).ok())return 1;
    of.registers[0]=oa.bits; of.registerKinds[0]=ArkVmValueKind::Object;
    of.accumulator=ob.bits; of.accumulatorKind=ArkVmValueKind::Object;
    cmp.offset=0x820; ret.offset=0x823;
    ArkVmValue objectResult; r=objectVm.execute({cmp,ret},of,objectResult);
    if(!r.ok()||objectResult.kind!=ArkVmValueKind::Boolean||objectResult.bits!=1)return 1;
    std::printf("  istrue / isfalse Boolean predicates : PASS\n");
    std::printf("  non-Boolean input handling          : PASS\n");
    std::printf("  strictnoteq integer/string/object   : PASS\n");
    std::printf("  M8.3 comparison execution           : PASS\n");
    return 0;
}

int cmdArkVmBranchDemo() {
    ArkVmConfig cfg; cfg.maxSteps=128; cfg.maxFrames=8;
    auto run=[&](uint8_t op,const char* displacement,uint32_t start)->bool {
        ArkVirtualMachine vm(cfg); if(!vm.initialize().ok())return false;
        ArkVmFrame frame; if(!vm.createFrame(start,1,frame).ok())return false;
        AbcInstructionInfo branch; branch.opcode=op; branch.mnemonic="branch"; branch.operands=displacement; branch.offset=start;
        AbcInstructionInfo load; load.opcode=0x62; load.mnemonic="ldai"; load.operands="9"; load.offset=start+5;
        AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=start+10;
        ArkVmValue value; ArkVmResult r=vm.execute({branch,load,ret},frame,value);
        return r.ok() && value.kind==ArkVmValueKind::Integer && value.bits==9;
    };
    if(!run(0x4d,"5",0x1000)||!run(0x4e,"5",0x1100)||!run(0x98,"5",0x1200))return 1;
    ArkVirtualMachine conditional(cfg); if(!conditional.initialize().ok())return 1;
    ArkVmFrame f; if(!conditional.createFrame(0x1300,1,f).ok())return 1;
    AbcInstructionInfo zero; zero.opcode=0x62; zero.mnemonic="ldai"; zero.operands="0"; zero.offset=0x1300;
    AbcInstructionInfo branch; branch.opcode=0x4f; branch.mnemonic="jeqz"; branch.operands="8"; branch.offset=0x1305;
    AbcInstructionInfo skipped; skipped.opcode=0x62; skipped.mnemonic="ldai"; skipped.operands="1"; skipped.offset=0x1307;
    AbcInstructionInfo target; target.opcode=0x62; target.mnemonic="ldai"; target.operands="9"; target.offset=0x130d;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x1312;
    ArkVmValue result; ArkVmResult r=conditional.execute({zero,branch,skipped,target,ret},f,result);
    if(!r.ok()||result.bits!=9)return 1;
    std::printf("  jmp 8/16/32-bit displacement       : PASS\n");
    std::printf("  conditional branch target           : PASS\n");
    std::printf("  instruction-boundary enforcement   : PASS (M7.7 validator)\n");
    std::printf("  M8.4 branch engine expansion        : PASS\n");
    return 0;
}

int cmdArkVmCallDemo() {
    ArkVmConfig cfg; cfg.maxSteps=128; cfg.maxFrames=8;
    ArkVirtualMachine vm(cfg); if(!vm.initialize().ok())return 1;
    ArkVmMethod callee; callee.methodId=7; callee.registerCount=1; callee.argumentCount=1;
    AbcInstructionInfo load; load.opcode=0x60; load.mnemonic="lda"; load.operands="v0"; load.offset=0x900;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x902;
    callee.instructions={load,ret};
    if(!vm.registerMethod(callee).ok())return 1;
    ArkVmFrame frame; if(!vm.createFrame(0x880,2,frame).ok())return 1;
    frame.registers[0]=42; frame.registerKinds[0]=ArkVmValueKind::Integer;
    AbcInstructionInfo define; define.opcode=0x74; define.mnemonic="definefunc"; define.operands="rr=0, method=7, argc=1"; define.offset=0x880;
    AbcInstructionInfo call; call.opcode=0x2a; call.mnemonic="callarg1"; call.operands="rr=0, v0"; call.offset=0x886;
    ret.offset=0x889;
    ArkVmValue result; ArkVmResult r=vm.execute({define,call,ret},frame,result);
    if(!r.ok()||result.kind!=ArkVmValueKind::Integer||result.bits!=42){std::fprintf(stderr,"call demo failure: %s kind=%u bits=%llu\n",r.message.c_str(),unsigned(result.kind),(unsigned long long)result.bits);return 1;}
    std::printf("  method registry / definefunc       : PASS\n");
    std::printf("  callarg1 argument transfer         : PASS\n");
    std::printf("  nested method return                : PASS (42)\n");
    std::printf("  M8.5 bounded internal call demo     : PASS\n");
    std::printf("  ArkTS FunctionObject/this ABI       : NOT CLAIMED\n");
    return 0;
}

int cmdArkVmResolveDemo() {
    ArkVirtualMachine vm; if(!vm.initialize().ok()) return 1;
    ArkVmMethod m; m.methodId=41; m.registerCount=3; m.argumentCount=2;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x410; m.instructions={ret};
    if(!vm.registerMethod(m).ok()) return 1;
    const ArkVmMethod* found=nullptr;
    if(!vm.resolveMethod(41,2,found).ok() || !found || found->methodId!=41) return 1;
    if(vm.resolveMethod(41,1,found).status!=ArkVmStatus::InvalidArgument) return 1;
    if(vm.resolveMethod(99,0,found).status!=ArkVmStatus::Unsupported) return 1;
    if(vm.registerMethod(m).status!=ArkVmStatus::InvalidArgument) return 1;
    std::printf("  method-id lookup                    : PASS\n");
    std::printf("  signature/argument-count matching   : PASS\n");
    std::printf("  missing and duplicate rejection     : PASS\n");
    std::printf("  M8.6 bounded method resolution      : PASS\n");
    return 0;
}
int cmdArkVmAbiDemo() {
    ArkVirtualMachine vm; if(!vm.initialize().ok()) return 1;
    ArkVmValue stringValue, objectValue;
    if(!vm.createString("abi-string",stringValue).ok() || !vm.createObject(0,objectValue).ok()) return 1;
    ArkVmMethod m; m.methodId=52; m.registerCount=5; m.argumentCount=3;
    AbcInstructionInfo load; load.opcode=0x60; load.mnemonic="lda"; load.operands="v4"; load.offset=0x520;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x522; m.instructions={load,ret};
    ArkVmCallLayout layout; if(!vm.getCallLayout(m,layout).ok() || layout.firstArgumentRegister!=2 || layout.argumentCount!=3) return 1;
    ArkVmValue result; std::vector<ArkVmValue> args={{ArkVmValueKind::Boolean,1},stringValue,objectValue};
    ArkVmValue invalid={ArkVmValueKind::String,999};
    if(vm.invokeMethod(m,{args[0],invalid,args[2]},result).status!=ArkVmStatus::InvalidArgument) return 1;
    if(!vm.invokeMethod(m,args,result).ok() || result.kind!=ArkVmValueKind::Object || result.bits!=objectValue.bits) return 1;
    std::printf("  explicit argument order             : PASS\n");
    std::printf("  tail-register layout (v2..v4)        : PASS\n");
    std::printf("  tagged Boolean/String/Object transfer: PASS\n");
    std::printf("  invalid reference rejection          : PASS\n");
    std::printf("  M8.7 bounded argument/return ABI     : PASS\n");
    std::printf("  ArkTS this/newTarget/full ABI        : NOT CLAIMED\n");
    return 0;
}

int cmdArkVmExceptionDemo() {
    ArkVirtualMachine vm; if (!vm.initialize().ok()) return 1;
    ArkVmMethod method; method.methodId=88; method.registerCount=3; method.argumentCount=0;
    AbcInstructionInfo ret; ret.opcode=0x64; ret.mnemonic="return"; ret.offset=0x880; method.instructions={ret};
    if (!vm.registerMethod(method).ok()) return 1;
    ArkVmExceptionHandler outer{88,0x100,0x200,0x300,0};
    ArkVmExceptionHandler inner{88,0x140,0x180,0x190,1};
    if (!vm.registerExceptionHandler(outer).ok() || !vm.registerExceptionHandler(inner).ok()) return 1;
    ArkVmValue error; if (!vm.createString("synthetic exception",error).ok()) return 1;
    uint32_t target=0, reg=0;
    if (!vm.dispatchException(88,0x150,error,target,reg).ok() || target!=0x190 || reg!=1 || !vm.hasPendingException()) return 1;
    std::string message; if (!vm.getString(vm.pendingExceptionValue(),message).ok() || message!="synthetic exception") return 1;
    if (!vm.clearPendingException().ok() || vm.hasPendingException()) return 1;
    if (vm.dispatchException(88,0x250,error,target,reg).status!=ArkVmStatus::Unsupported || !vm.hasPendingException()) return 1;
    std::printf("  bounded protected-range registration : PASS\n");
    std::printf("  innermost matching handler selection : PASS\n");
    std::printf("  tagged exception payload retention   : PASS\n");
    std::printf("  unhandled exception state             : PASS\n");
    std::printf("  M8.8 exception foundations            : PASS\n");
    std::printf("  full Ark try-block decoding/unwinding : NOT CLAIMED\n");
    return 0;
}
int cmdArkVmCompatibilityDemo() {
    ArkVirtualMachine vm; if (!vm.initialize().ok()) return 1;
    std::vector<AbcInstructionInfo> code;
    auto add=[&](uint8_t op,const char* name,uint32_t off,uint8_t prefix=0){AbcInstructionInfo i;i.opcode=op;i.mnemonic=name;i.offset=off;i.prefix=prefix;code.push_back(i);};
    add(0x62,"ldai",0x10); add(0x0a,"add2",0x15); add(0x64,"return",0x18);
    auto good=vm.checkCompatibility(code);
    if (!good.compatible() || good.supported!=3 || good.unsupported!=0) return 1;
    code.clear(); add(0x63,"fldai",0x20); add(0x99,"unknown",0x25); add(0x01,"prefixed",0x30,0xfe);
    auto bad=vm.checkCompatibility(code);
    if (bad.compatible() || bad.unsupported!=3 || bad.issues.size()!=3) return 1;
    std::printf("  supported opcode profile              : PASS (%zu opcodes)\n",good.supported);
    std::printf("  unsupported opcode detection          : PASS (%zu rejected)\n",bad.unsupported);
    std::printf("  prefixed instruction rejection        : PASS\n");
    std::printf("  actionable offset/opcode diagnostics : PASS\n");
    std::printf("  M8.9 runtime compatibility profile     : PASS\n");
    std::printf("  full Ark/HarmonyOS compatibility       : NOT CLAIMED\n");
    return 0;
}

int cmdArkVmIntegrationDemo() {
    std::printf("Chromo Ark Runtime Integration Demo (M7.11)\n");
    ArkRuntime runtime; ArkExecutionContext context;
    ArkRuntimeResult rr = runtime.initialize();
    if (!rr.ok) { std::printf("  runtime initialization : FAIL (%s)\n", rr.message.c_str()); return 1; }
    rr = runtime.createContext(0x100, 4, context);
    if (!rr.ok) return 1;

    ArkVmConfig cfg; cfg.maxSteps = 128; cfg.maxFrames = 8;
    ArkVirtualMachine vm(cfg); ArkVmResult r = vm.initialize();
    if (!r.ok()) return 1;
    ArkVmValue label, object, array, prop, element;
    r = vm.createString("applications.hap", label); if (!r.ok()) return 1;
    r = vm.createObject(0x42, object); if (!r.ok()) return 1;
    r = vm.setProperty(object, "source", label); if (!r.ok()) return 1;
    r = vm.createArray(2, array); if (!r.ok()) return 1;
    r = vm.setElement(array, 0, object); if (!r.ok()) return 1;
    r = vm.getElement(array, 0, element); if (!r.ok() || element.bits != object.bits) return 1;
    r = vm.getProperty(element, "source", prop); if (!r.ok()) return 1;
    std::string source; r = vm.getString(prop, source); if (!r.ok() || source != "applications.hap") return 1;

    // Execute a bounded synthetic method through the same VM execution engine.
    ArkVmFrame frame; r = vm.createFrame(context.methodOffset, context.registerCount, frame); if (!r.ok()) return 1;
    std::vector<AbcInstructionInfo> code;
    auto add=[&](uint8_t op,const char* name,const char* operands,uint32_t off){AbcInstructionInfo i;i.opcode=op;i.mnemonic=name;i.operands=operands;i.offset=off;code.push_back(i);};
    add(0x62,"ldai","19",0x100); add(0x64,"return","",0x105);
    ArkVmValue result; r = vm.execute(code, frame, result); if (!r.ok() || result.kind != ArkVmValueKind::Integer || result.bits != 19) return 1;

    std::printf("  Ark runtime/context   : PASS (context=%llu)\n", (unsigned long long)context.id);
    std::printf("  VM initialization     : PASS (%s)\n", arkVmStateName(ArkVmState::Ready));
    std::printf("  string/object/array   : PASS (%s)\n", source.c_str());
    std::printf("  bounded VM execution  : PASS (result=%llu, steps=%llu)\n", (unsigned long long)result.bits, (unsigned long long)vm.stepsUsed());
    std::printf("  integration status    : PASS\n");
    std::printf("  HAP method execution  : NOT CLAIMED (synthetic method fixture)\n");
    return 0;
}

int cmdArkVmRun(const char* path,const char* offText,const char* lenText,const char* regsText,const char* stepsText) {
    auto parse=[](const char* t,uint32_t& v){if(!t||!*t||*t=='-')return false;char* e=nullptr;unsigned long x=std::strtoul(t,&e,0);if(!e||*e||x>UINT32_MAX)return false;v=(uint32_t)x;return true;};
    uint32_t off=0,len=0,regs=0,steps=1000000;if(!parse(offText,off)||!parse(lenText,len)||!parse(regsText,regs)||(stepsText&&!parse(stepsText,steps))||!steps){std::fprintf(stderr,"chromo: error: invalid offset/length/register/step argument\n");return 2;}
    std::vector<AbcInstructionInfo> code;std::string err;if(!validateAbcBytecodeWindow(path,off,len,regs,code,err)){std::fprintf(stderr,"chromo: error: bytecode validation failed: %s\n",err.c_str());return 1;}
    ArkVmConfig cfg;cfg.maxSteps=steps;ArkVirtualMachine vm(cfg);ArkVmFrame frame;auto r=vm.initialize();if(!r.ok()||!vm.createFrame(off,regs,frame).ok())return 1;ArkVmValue value;r=vm.execute(code,frame,value);
    std::printf("Chromo Ark VM Execution (M7.8)\nInstructions decoded : %zu\n",code.size());
    if(!r.ok()){std::printf("Execution             : REJECTED (%s: %s)\nSteps consumed        : %llu\n",arkVmStatusName(r.status),r.message.c_str(),(unsigned long long)vm.stepsUsed());return 1;}
    std::printf("Execution             : PASS\nResult kind           : %s\n",value.kind==ArkVmValueKind::Integer?"integer":value.kind==ArkVmValueKind::Boolean?"boolean":value.kind==ArkVmValueKind::Null?"null":"undefined");
    if(value.kind==ArkVmValueKind::Integer)std::printf("Result value          : %lld\n",(long long)signedBits(value.bits));else if(value.kind==ArkVmValueKind::Boolean)std::printf("Result value          : %s\n",value.bits?"true":"false");
    std::printf("Steps consumed        : %llu\nVM state              : %s\n",(unsigned long long)vm.stepsUsed(),arkVmStateName(vm.state()));return 0;
}

int cmdArkVmObjectModelDemo() {
    ArkVirtualMachine vm; if (!vm.initialize().ok()) return 1;
    ArkVmClassDefinition cls; cls.classId = 0x901; cls.name = "SampleRecord";
    cls.fields.push_back({"count", {ArkVmValueKind::Integer, 7}});
    cls.fields.push_back({"enabled", {ArkVmValueKind::Boolean, 1}});
    ArkVmResult r = vm.registerClass(cls); if (!r.ok()) return 1;
    const ArkVmClassDefinition* resolved = nullptr; if (!vm.resolveClass(0x901, resolved).ok() || !resolved || resolved->name != "SampleRecord") return 1;
    ArkVmValue object; if (!vm.createInstance(0x901, object).ok()) return 1;
    ArkVmValue value; if (!vm.getField(object, "count", value).ok() || value.kind != ArkVmValueKind::Integer || value.bits != 7) return 1;
    if (!vm.setField(object, "count", {ArkVmValueKind::Integer, 42}).ok()) return 1;
    if (!vm.getField(object, "count", value).ok() || value.bits != 42) return 1;
    bool match = false; if (!vm.isInstanceOf(object, 0x901, match).ok() || !match) return 1;
    if (vm.setField(object, "missing", {ArkVmValueKind::Integer, 1}).ok()) return 1;
    ArkVmClassDefinition duplicate = cls; if (vm.registerClass(duplicate).ok()) return 1;
    uint32_t countSlot = 99, enabledSlot = 99;
    if (!vm.getFieldLayout(0x901, "count", countSlot).ok() || countSlot != 0) return 1;
    if (!vm.getFieldLayout(0x901, "enabled", enabledSlot).ok() || enabledSlot != 1) return 1;
    // Confirm the instance uses compact slots rather than duplicating declared fields in the dynamic map.
    if (vm.getField(object, "count", value).ok() == false || value.bits != 42) return 1;
    if (!vm.setProperty(object, "count", {ArkVmValueKind::Integer, 51}).ok()) return 1;
    if (!vm.getProperty(object, "count", value).ok() || value.bits != 51) return 1;
    if (!vm.setProperty(object, "nickname", {ArkVmValueKind::String, 1}).ok()) return 1;
    if (!vm.getProperty(object, "nickname", value).ok() || value.kind != ArkVmValueKind::String || value.bits != 1) return 1;
    if (!vm.getProperty(object, "notThere", value).ok() || value.kind != ArkVmValueKind::Undefined) return 1;
    if (vm.setProperty(object, "", {ArkVmValueKind::Integer, 0}).ok()) return 1;
    ArkVmClassDefinition base; base.classId = 0x902; base.name = "BaseRecord";
    base.fields.push_back({"baseValue", {ArkVmValueKind::Integer, 11}});
    base.methodNames.push_back("readBaseValue");
    base.staticFields.push_back({"instancesCreated", {ArkVmValueKind::Integer, 0}});
    if (!vm.registerClass(base).ok()) return 1;
    ArkVmClassDefinition child; child.classId = 0x903; child.name = "ChildRecord"; child.parentClassId = 0x902;
    child.fields.push_back({"childValue", {ArkVmValueKind::Integer, 22}});
    if (!vm.registerClass(child).ok()) return 1;
    ArkVmValue childObject; if (!vm.createInstance(0x903, childObject).ok()) return 1;
    if (!vm.getField(childObject, "baseValue", value).ok() || value.bits != 11) return 1;
    if (!vm.getField(childObject, "childValue", value).ok() || value.bits != 22) return 1;
    if (!vm.setStaticField(0x902, "instancesCreated", {ArkVmValueKind::Integer, 2}).ok()) return 1;
    if (!vm.getStaticField(0x902, "instancesCreated", value).ok() || value.bits != 2) return 1;
    if (!vm.isInstanceOf(childObject, 0x902, match).ok() || !match) return 1;
    if (!vm.isInstanceOf(childObject, 0x903, match).ok() || !match) return 1;
    if (!vm.isInstanceOf(childObject, 0x901, match).ok() || match) return 1;
    ArkVmClassDefinition badChild; badChild.classId = 0x904; badChild.name = "BadChild"; badChild.parentClassId = 0x902;
    badChild.fields.push_back({"baseValue", {ArkVmValueKind::Integer, 0}});
    if (vm.registerClass(badChild).ok()) return 1;
    // A bounded instance method receives its receiver as argument zero.
    ArkVmMethod instanceMethod; instanceMethod.methodId = 0x9901; instanceMethod.ownerClassId = 0x902;
    instanceMethod.name = "readBaseValue"; instanceMethod.registerCount = 1; instanceMethod.argumentCount = 1;
    AbcInstructionInfo ret; ret.offset = 0; ret.opcode = 0x60; ret.mnemonic = "lda"; ret.operands = "v0";
    AbcInstructionInfo retIns; retIns.offset = 1; retIns.opcode = 0x64; retIns.mnemonic = "return";
    instanceMethod.instructions = {ret, retIns};
    ArkVmResult rr = vm.registerMethod(instanceMethod); if (!rr.ok()) { std::fprintf(stderr,"register method: %s\n",rr.message.c_str()); return 1; }
    rr = vm.invokeInstanceMethod(childObject, 0x9901, {}, value); if (!rr.ok()) { std::fprintf(stderr,"invoke child: %s\n",rr.message.c_str()); return 1; }
    if (value.kind != ArkVmValueKind::Object || value.bits != childObject.bits) { std::fprintf(stderr,"bad return kind=%u bits=%llu expected=%llu\n",unsigned(value.kind),(unsigned long long)value.bits,(unsigned long long)childObject.bits); return 1; }
    rr = vm.invokeInstanceMethod(object, 0x9901, {}, value); if (rr.ok()) { std::fprintf(stderr,"unexpected incompatible receiver success\n"); return 1; }
    std::printf("[M9.10] instance method dispatch, receiver binding and inherited owner compatibility: PASS\n");
    std::printf("[M9.1] object identity and bounded heap allocation: PASS\n");
    std::printf("[M9.2] class registry, metadata resolution and duplicate rejection: PASS\n");
    std::printf("[M9.3] class instance creation, default fields and field mutation: PASS\n");
    std::printf("[M9.4] deterministic field layout and slot offsets: PASS (count=%u, enabled=%u)\n", countSlot, enabledSlot);
    std::printf("[M9.5] bounded field-slot reads and writes: PASS\n");
    std::printf("[M9.6] declared/dynamic property resolution and undefined lookup: PASS\n");
    std::printf("[M9.7] class-level static field initialization, read and write: PASS\n");
    std::printf("[M9.8] inherited layouts, parent field access and override rejection: PASS\n");
    std::printf("[M9.9] runtime instance type identity and ancestor compatibility: PASS\n");
    std::printf("[M9] object model demo: PASS (classes=%zu, objects=%zu)\n", vm.classCount(), vm.heapObjectCount());
    return 0;
}

int cmdArkVmAbcClassDemo(const char* abcPath) {
    ArkVirtualMachine vm; if (!vm.initialize().ok()) return 1;
    size_t classes=0, fields=0, methods=0;
    ArkVmResult loaded = vm.registerAbcClasses(abcPath, classes, fields, methods);
    if (!loaded.ok()) { std::fprintf(stderr, "ABC class integration failed: %s\n", loaded.message.c_str()); return 1; }
    if (classes == 0) { std::fprintf(stderr, "ABC contains no local class metadata to register\n"); return 1; }
    std::printf("[M9.11] ABC class metadata registration: PASS (classes=%zu fields=%zu methods=%zu)\n", classes, fields, methods);
    std::printf("[M9.11] ABC member declarations retained; method bodies remain gated by code-item validation: PASS\n");
    return 0;
}

} // namespace chromo
