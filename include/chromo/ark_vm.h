#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>

namespace chromo {
enum class ArkVmState { Created, Ready, Halted, Failed };
enum class ArkVmStatus { Ok, InvalidState, InvalidArgument, ResourceLimit, Unsupported, TypeError, DivideByZero, ArithmeticOverflow };
enum class ArkVmValueKind { Undefined, Null, Boolean, Integer, Double, Object, String, Function };
struct ArkVmValue { ArkVmValueKind kind = ArkVmValueKind::Undefined; uint64_t bits = 0; };
struct ArkVmConfig {
    uint32_t maxRegisters = 65536;
    uint64_t maxSteps = 1000000;
    uint32_t maxFrames = 256;
    uint32_t maxHeapObjects = 4096;
    uint32_t maxPropertiesPerObject = 1024;
    uint32_t maxArrayElements = 65536;
    uint32_t maxStrings = 16384;
    uint32_t maxStringBytes = 1048576;
};
struct ArkVmFieldDefinition { std::string name; ArkVmValue initialValue{}; };
struct ArkVmFieldLayout { std::string name; uint32_t slot = 0; ArkVmValue initialValue{}; };
struct ArkVmClassDefinition { uint32_t classId = 0; std::string name; uint32_t parentClassId = 0; std::vector<ArkVmFieldDefinition> fields; std::vector<ArkVmFieldDefinition> staticFields; std::vector<ArkVmFieldLayout> layout; std::vector<std::string> methodNames; };
struct ArkVmObject {
    uint64_t id = 0;
    uint32_t classId = 0;
    bool isArray = false;
    std::unordered_map<std::string, struct ArkVmValue> properties;
    std::vector<struct ArkVmValue> fieldSlots;
    std::vector<struct ArkVmValue> elements;
};
struct ArkVmFrame {
    uint64_t id = 0;
    uint32_t methodOffset = 0;
    uint32_t registerCount = 0;
    uint32_t pc = 0;
    uint64_t accumulator = 0;
    std::vector<uint64_t> registers;
    std::vector<ArkVmValueKind> registerKinds;
    ArkVmValueKind accumulatorKind = ArkVmValueKind::Undefined;
};
struct ArkVmResult { ArkVmStatus status = ArkVmStatus::Ok; std::string message; bool ok() const { return status == ArkVmStatus::Ok; } };
struct ArkVmCallLayout { uint32_t firstArgumentRegister = 0; uint32_t argumentCount = 0; };
struct ArkVmExceptionHandler { uint32_t methodId=0, startOffset=0, endOffset=0, handlerOffset=0, catchRegister=0; };
struct ArkVmCompatibilityReport { size_t supported=0, unsupported=0; std::vector<std::string> issues; bool compatible() const { return unsupported==0; } };
struct ArkVmMethod {
    uint32_t methodId = 0;
    uint32_t registerCount = 0;
    uint32_t argumentCount = 0;
    uint32_t ownerClassId = 0;
    std::string name;
    std::vector<struct AbcInstructionInfo> instructions;
};
class ArkVirtualMachine {
public:
    explicit ArkVirtualMachine(const ArkVmConfig& config = {});
    ArkVmResult initialize();
    ArkVmResult createFrame(uint32_t methodOffset, uint32_t registerCount, ArkVmFrame& out);
    ArkVmResult readRegister(const ArkVmFrame& frame, uint32_t index, uint64_t& out) const;
    ArkVmResult writeRegister(ArkVmFrame& frame, uint32_t index, uint64_t value) const;
    ArkVmResult setAccumulator(ArkVmFrame& frame, uint64_t value) const;
    ArkVmResult consumeStep();
    ArkVmResult execute(const std::vector<struct AbcInstructionInfo>& instructions, ArkVmFrame& frame, ArkVmValue& result);
    ArkVmResult invokeMethod(const ArkVmMethod& method, const std::vector<ArkVmValue>& arguments, ArkVmValue& result);
    ArkVmResult registerMethod(const ArkVmMethod& method);
    ArkVmResult invokeInstanceMethod(const ArkVmValue& receiver, uint32_t methodId, const std::vector<ArkVmValue>& arguments, ArkVmValue& result);
    ArkVmResult registerAbcClasses(const std::string& abcPath, size_t& registeredClasses, size_t& registeredFields, size_t& registeredMethods);
    ArkVmResult resolveMethod(uint32_t methodId, uint32_t argumentCount, const ArkVmMethod*& out) const;
    ArkVmResult getCallLayout(const ArkVmMethod& method, ArkVmCallLayout& out) const;
    ArkVmResult registerExceptionHandler(const ArkVmExceptionHandler& handler);
    ArkVmResult dispatchException(uint32_t methodId, uint32_t throwOffset, const ArkVmValue& exception, uint32_t& handlerOffset, uint32_t& catchRegister);
    bool hasPendingException() const { return pendingException_; }
    ArkVmValue pendingExceptionValue() const { return pendingExceptionValue_; }
    ArkVmResult clearPendingException();
    ArkVmCompatibilityReport checkCompatibility(const std::vector<struct AbcInstructionInfo>& instructions) const;
    ArkVmResult registerClass(const ArkVmClassDefinition& definition);
    ArkVmResult resolveClass(uint32_t classId, const ArkVmClassDefinition*& out) const;
    ArkVmResult createInstance(uint32_t classId, ArkVmValue& out);
    ArkVmResult setField(const ArkVmValue& object, const std::string& field, const ArkVmValue& value);
    ArkVmResult getField(const ArkVmValue& object, const std::string& field, ArkVmValue& out) const;
    ArkVmResult isInstanceOf(const ArkVmValue& object, uint32_t classId, bool& out) const;
    ArkVmResult setStaticField(uint32_t classId, const std::string& field, const ArkVmValue& value);
    ArkVmResult getStaticField(uint32_t classId, const std::string& field, ArkVmValue& out) const;
    ArkVmResult getFieldLayout(uint32_t classId, const std::string& field, uint32_t& slot) const;
    ArkVmResult setPropertyValue(const ArkVmValue& object, const std::string& key, const ArkVmValue& value);
    size_t classCount() const { return classes_.size(); }
    ArkVmResult createObject(uint32_t classId, ArkVmValue& out);
    ArkVmResult setProperty(const ArkVmValue& object, const std::string& key, const ArkVmValue& value);
    ArkVmResult getProperty(const ArkVmValue& object, const std::string& key, ArkVmValue& out) const;
    ArkVmResult createArray(uint32_t length, ArkVmValue& out);
    ArkVmResult setElement(const ArkVmValue& array, uint32_t index, const ArkVmValue& value);
    ArkVmResult getElement(const ArkVmValue& array, uint32_t index, ArkVmValue& out) const;
    ArkVmResult createString(const std::string& utf8, ArkVmValue& out);
    ArkVmResult getString(const ArkVmValue& value, std::string& out) const;
    ArkVmResult stringEquals(const ArkVmValue& a, const ArkVmValue& b, bool& out) const;
    size_t stringCount() const { return strings_.size(); }
    size_t heapObjectCount() const { return heap_.size(); }
    ArkVmResult halt();
    ArkVmState state() const { return state_; }
    uint64_t stepsUsed() const { return stepsUsed_; }
    size_t frameCount() const { return frameCount_; }
    const ArkVmConfig& config() const { return config_; }
private:
    ArkVmConfig config_;
    ArkVmState state_ = ArkVmState::Created;
    uint64_t nextFrameId_ = 1;
    uint64_t stepsUsed_ = 0;
    size_t frameCount_ = 0;
    size_t executionDepth_ = 0;
    uint64_t nextObjectId_ = 1;
    std::unordered_map<uint64_t, ArkVmObject> heap_;
    std::unordered_map<uint32_t, ArkVmClassDefinition> classes_;
    std::unordered_map<uint32_t, std::unordered_map<std::string, ArkVmValue>> staticFieldValues_;
    std::unordered_map<uint32_t, ArkVmMethod> methods_;
    std::unordered_map<uint32_t, uint32_t> abcClassIds_;
    std::vector<ArkVmExceptionHandler> exceptionHandlers_;
    bool pendingException_ = false;
    ArkVmValue pendingExceptionValue_{};
    std::vector<std::string> strings_;
    size_t stringBytes_ = 0;
    ArkVmObject* findObject(const ArkVmValue& value);
    const ArkVmObject* findObject(const ArkVmValue& value) const;
};
const char* arkVmStateName(ArkVmState state);
const char* arkVmStatusName(ArkVmStatus status);
int cmdArkVmInspect();
int cmdArkVmDemo();
int cmdArkVmInvokeDemo();
int cmdArkVmDataDemo();
int cmdArkVmStringDemo();
int cmdArkVmIntegrationDemo();
int cmdArkVmOpcodeDemo();
int cmdArkVmUnaryDemo();
int cmdArkVmComparisonDemo();
int cmdArkVmCallDemo();
int cmdArkVmResolveDemo();
int cmdArkVmAbiDemo();
int cmdArkVmExceptionDemo();
int cmdArkVmCompatibilityDemo();
int cmdArkVmBranchDemo();
int cmdArkVmObjectModelDemo();
int cmdArkVmAbcClassDemo(const char* abcPath);
int cmdArkVmRun(const char* path, const char* offsetText, const char* lengthText, const char* registersText, const char* stepsText = nullptr);
} // namespace chromo
