#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace chromo {
constexpr uint32_t ABC_HEADER_SIZE = 60;
struct AbcHeader {
    bool magicOk = false;
    uint32_t checksum = 0;
    uint8_t version[4]{};
    uint32_t fileSize = 0, actualSize = 0;
    uint32_t foreignOff = 0, foreignSize = 0;
    uint32_t numClasses = 0, classIndexOff = 0;
    uint32_t numLnps = 0, lnpIndexOff = 0;
    uint32_t numLiteralArrays = 0, literalArrayIndexOff = 0;
    bool modernIndexLayout = false; // ArkTS bytecode layout: reserved header slots + two region indexes
    uint32_t numIndexRegions = 0, indexSectionOff = 0;
};
struct AbcRegion {
    uint32_t startOff=0, endOff=0;
    uint32_t classCount=0, classOff=0;
    uint32_t methodCount=0, methodOff=0;
    uint32_t fieldCount=0, fieldOff=0;
    uint32_t protoCount=0, protoOff=0;
    uint32_t methodStringLiteralCount=0, methodStringLiteralOff=0;
};
struct AbcClassInfo {
    uint32_t offset = 0;
    std::string name;
    bool foreign = false;
};
struct AbcClassMetadata {
    AbcClassInfo identity;
    uint32_t classLinkOrReserved = 0;
    uint32_t accessFlags = 0;
    uint32_t fieldCount = 0;
    uint32_t methodCount = 0;
};
struct AbcMemberInfo {
    bool method = false;
    size_t classIndex = 0;
    std::string className;
    std::string name;
    uint32_t recordOffset = 0;
    uint16_t ownerIndex = 0;
    uint16_t typeOrProtoIndex = 0;
    uint32_t accessFlags = 0;
    uint32_t taggedValueCount = 0;
    bool foreignClass = false;
    bool hasCode = false;
    uint32_t codeOffset = 0;
};
struct AbcCodeItemInfo {
    size_t classIndex = 0;
    std::string className, methodName;
    uint32_t methodRecordOffset = 0, codeOffset = 0;
    uint32_t numVregs = 0, numArgs = 0, codeSize = 0, triesSize = 0;
    uint32_t instructionsOffset = 0;
};
struct AbcInstructionInfo {
    uint32_t offset = 0;
    uint8_t opcode = 0;
    uint8_t prefix = 0;
    uint32_t size = 0;
    std::string mnemonic;
    std::string operands;
    std::string rawBytes;
};
struct AbcLiteralInfo { uint32_t index = 0; uint32_t offset = 0; uint8_t tag = 0; uint64_t rawValue = 0; std::string type; std::string display; };
struct AbcStructure {
    AbcHeader header;
    std::vector<uint32_t> classOffsets, lnpOffsets, literalArrayOffsets;
    std::vector<AbcRegion> regions;
    std::vector<std::string> warnings;
};
bool readAbcHeader(const std::string& path, AbcHeader& h, std::string& err);
bool readAbcHeader(const std::vector<uint8_t>& bytes, AbcHeader& h, std::string& err);
bool readAbcStructure(const std::vector<uint8_t>& bytes, AbcStructure& s, std::string& err);
bool readAbcStructure(const std::string& path, AbcStructure& s, std::string& err);
bool readAbcClasses(const std::string& path, const AbcStructure& s, std::vector<AbcClassInfo>& classes, std::string& err);
bool readAbcClassMetadata(const std::string& path, const AbcStructure& s, std::vector<AbcClassMetadata>& classes, std::string& err);
bool readAbcMembers(const std::string& path, const AbcStructure& s, std::vector<AbcMemberInfo>& members, std::string& err);
bool readAbcCodeItems(const std::string& path, const AbcStructure& s, const std::vector<AbcMemberInfo>& members, std::vector<AbcCodeItemInfo>& items, std::string& err);
bool decodeAbcInstructions(const std::string& path, uint32_t offset, uint32_t length, std::vector<AbcInstructionInfo>& instructions, std::string& err);
bool validateAbcBytecodeWindow(const std::string& path, uint32_t offset, uint32_t length, uint32_t numVregs, std::vector<AbcInstructionInfo>& instructions, std::string& err, uint32_t numArgs = 0);
bool readAbcLiterals(const std::string& path, uint32_t offset, std::vector<AbcLiteralInfo>& literals, uint32_t& declaredCount, bool& stoppedAtArray, std::string& err);
std::string abcVersionString(const AbcHeader& h);
}
