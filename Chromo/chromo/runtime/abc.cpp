#include "chromo/abc.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <limits>
#include <utility>
namespace chromo {
static uint32_t u32(const uint8_t* b) { return uint32_t(b[0]) | (uint32_t(b[1]) << 8) | (uint32_t(b[2]) << 16) | (uint32_t(b[3]) << 24); }
static bool spanOk(uint32_t off, uint64_t count, uint64_t width, uint32_t size) {
    if (count == 0) return off == 0 || off <= size;
    if (off < ABC_HEADER_SIZE || off > size) return false;
    return count <= (uint64_t(size) - off) / width;
}
static bool loadFile(const std::string& path, std::vector<uint8_t>& b, std::string& err) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { err="cannot open file"; return false; }
    if (std::fseek(f,0,SEEK_END)!=0) { std::fclose(f); err="cannot seek file"; return false; }
    long sz=std::ftell(f);
    if (sz < 0 || static_cast<unsigned long>(sz)>0xffffffffUL) { std::fclose(f); err="invalid or oversized ABC file"; return false; }
    std::rewind(f); b.resize(static_cast<size_t>(sz));
    bool ok=b.empty() || std::fread(b.data(),1,b.size(),f)==b.size(); std::fclose(f);
    if(!ok){err="short read";return false;} return true;
}
bool readAbcHeader(const std::vector<uint8_t>& b, AbcHeader& h, std::string& err) {
    h.actualSize=static_cast<uint32_t>(b.size());
    if(b.size()<ABC_HEADER_SIZE){err="file too small for the 60-byte Panda ABC header";return false;}
    static const uint8_t magic[8]={'P','A','N','D','A',0,0,0};
    h.magicOk=std::memcmp(b.data(),magic,8)==0;
    if(!h.magicOk){err="bad magic: not an Ark bytecode (.abc) file";return false;}
    h.checksum=u32(b.data()+8); std::memcpy(h.version,b.data()+12,4); h.fileSize=u32(b.data()+16);
    if(h.fileSize!=h.actualSize){err="header file_size does not match actual size (truncated/corrupt)";return false;}
    h.foreignOff=u32(b.data()+20); h.foreignSize=u32(b.data()+24);
    h.numClasses=u32(b.data()+28); h.classIndexOff=u32(b.data()+32);
    h.numLnps=u32(b.data()+36); h.lnpIndexOff=u32(b.data()+40);
    // ArkTS ABC v12+ repurposes the legacy literal-array header slots as reserved fields.
    // Its IndexHeader has ClassRegionIndex + MethodStringLiteralRegionIndex; the final
    // three uint32 fields in each 40-byte IndexHeader are reserved, not extra counts.
    h.modernIndexLayout = h.version[0] >= 12;
    if (!h.modernIndexLayout) {
        h.numLiteralArrays=u32(b.data()+44); h.literalArrayIndexOff=u32(b.data()+48);
    }
    h.numIndexRegions=u32(b.data()+52); h.indexSectionOff=u32(b.data()+56);
    if(h.foreignSize && (h.foreignOff<ABC_HEADER_SIZE || h.foreignOff>h.fileSize || h.foreignSize>h.fileSize-h.foreignOff)) {err="foreign region is outside file bounds";return false;}
    return true;
}
bool readAbcHeader(const std::string& path, AbcHeader& h, std::string& err){std::vector<uint8_t>b;if(!loadFile(path,b,err))return false;return readAbcHeader(b,h,err);}
static bool readOffsets(const std::vector<uint8_t>& b,uint32_t off,uint32_t count,std::vector<uint32_t>& out,const char* label,std::string& err){
    if(!spanOk(off,count,4,static_cast<uint32_t>(b.size()))){err=std::string(label)+" index table is outside file bounds";return false;}
    out.clear();out.reserve(count);
    for(uint32_t i=0;i<count;++i){uint32_t v=u32(b.data()+off+uint64_t(i)*4);if(v<ABC_HEADER_SIZE||v>=b.size()){err=std::string(label)+" index entry "+std::to_string(i)+" points outside valid entity area";return false;}out.push_back(v);}return true;
}
bool readAbcStructure(const std::vector<uint8_t>& b,AbcStructure& s,std::string& err){
    if(!readAbcHeader(b,s.header,err)) return false;
    const auto& h=s.header;
    if(!readOffsets(b,h.classIndexOff,h.numClasses,s.classOffsets,"class",err))return false;
    if(!readOffsets(b,h.lnpIndexOff,h.numLnps,s.lnpOffsets,"line-number",err))return false;
    if(!h.modernIndexLayout && !readOffsets(b,h.literalArrayIndexOff,h.numLiteralArrays,s.literalArrayOffsets,"literal-array",err))return false;
    if(!spanOk(h.indexSectionOff,h.numIndexRegions,40,h.fileSize)){err="region index table is outside file bounds";return false;}
    s.regions.clear();s.regions.reserve(h.numIndexRegions);
    uint32_t previousEnd=0;
    for(uint32_t i=0;i<h.numIndexRegions;++i){
        const uint8_t* p=b.data()+h.indexSectionOff+uint64_t(i)*40; AbcRegion r;
        r.startOff=u32(p);r.endOff=u32(p+4);r.classCount=u32(p+8);r.classOff=u32(p+12);
        if (h.modernIndexLayout) {
            // ArkTS v12+ IndexHeader: class region index (8 bytes),
            // method/string/literal region index (8 bytes), then 3 reserved words.
            r.methodStringLiteralCount=u32(p+16);
            r.methodStringLiteralOff=u32(p+20);
        } else {
            // Legacy Panda format: four independent region index tables.
            r.methodCount=u32(p+16);r.methodOff=u32(p+20);
            r.fieldCount=u32(p+24);r.fieldOff=u32(p+28);
            r.protoCount=u32(p+32);r.protoOff=u32(p+36);
        }
        if(r.startOff<ABC_HEADER_SIZE||r.endOff<=r.startOff||r.endOff>h.fileSize){err="region "+std::to_string(i)+" has invalid start/end bounds";return false;}
        if(i&&r.startOff<previousEnd){err="region index is unsorted or regions overlap";return false;} previousEnd=r.endOff;
        std::vector<std::pair<uint32_t,uint32_t>> indexes;
        indexes.emplace_back(r.classOff,r.classCount);
        if (h.modernIndexLayout) indexes.emplace_back(r.methodStringLiteralOff,r.methodStringLiteralCount);
        else {
            indexes.emplace_back(r.methodOff,r.methodCount);
            indexes.emplace_back(r.fieldOff,r.fieldCount);
            indexes.emplace_back(r.protoOff,r.protoCount);
        }
        for(const auto& x : indexes){
            if(x.second>65536){err="region "+std::to_string(i)+" index count exceeds 16-bit index limit";return false;}
            if(!spanOk(x.first,x.second,4,h.fileSize)){err="region "+std::to_string(i)+" sub-index table is outside file bounds";return false;}
        }
        s.regions.push_back(r);
    }
    return true;
}
bool readAbcStructure(const std::string& path,AbcStructure& s,std::string& err){std::vector<uint8_t>b;if(!loadFile(path,b,err))return false;return readAbcStructure(b,s,err);}

static bool readUleb(const std::vector<uint8_t>& b, size_t& pos, uint32_t& value, std::string& err) {
    value = 0;
    for (unsigned i = 0; i < 5; ++i) {
        if (pos >= b.size()) { err = "truncated ULEB128 value"; return false; }
        uint8_t byte = b[pos++];
        if (i == 4 && (byte & 0xf0U)) { err = "ULEB128 value overflows 32 bits"; return false; }
        value |= uint32_t(byte & 0x7fU) << (i * 7U);
        if ((byte & 0x80U) == 0) return true;
    }
    err = "ULEB128 value is too long";
    return false;
}

static bool readAbcStringAt(const std::vector<uint8_t>& b, uint32_t off, std::string& out, std::string& err, size_t* nextPos = nullptr) {
    if (off < ABC_HEADER_SIZE || off >= b.size()) { err = "string offset is outside the entity area"; return false; }
    size_t pos = off;
    uint32_t encoded = 0;
    if (!readUleb(b, pos, encoded, err)) return false;
    const uint32_t utf16Length = encoded >> 1U;
    const bool ascii = (encoded & 1U) != 0;
    if (utf16Length > 1024U * 1024U) { err = "string UTF-16 length exceeds the 1 Mi-unit safety limit"; return false; }
    const size_t maxBytes = ascii ? utf16Length : static_cast<size_t>(utf16Length) * 3U;
    if (pos > b.size() || maxBytes > b.size() - pos) { err = "string payload exceeds file bounds"; return false; }
    size_t end = pos;
    if (ascii) {
        end = pos + utf16Length;
        if (end >= b.size() || b[end] != 0) { err = "ASCII string is missing its NUL terminator"; return false; }
        out.clear(); out.reserve(utf16Length);
        for (size_t i = pos; i < end; ++i) {
            if (b[i] == 0 || b[i] > 0x7f) { err = "ASCII string contains a non-ASCII byte"; return false; }
            out.push_back(static_cast<char>(b[i]));
        }
        if (nextPos) *nextPos = end + 1;
        return true;
    }
    const size_t limit = std::min(b.size(), pos + maxBytes);
    while (end < limit && b[end] != 0) ++end;
    if (end == limit || end >= b.size()) { err = "MUTF-8 string is unterminated or exceeds its declared length bound"; return false; }
    // Preserve non-ASCII MUTF-8 bytes as escaped octets. This avoids pretending
    // Modified UTF-8 (including encoded NUL and surrogate pairs) is UTF-8.
    out.clear();
    static const char hex[] = "0123456789abcdef";
    for (size_t i = pos; i < end; ++i) {
        const uint8_t c = b[i];
        if (c >= 0x20 && c <= 0x7e && c != '\\') out.push_back(static_cast<char>(c));
        else if (c == '\\') out += "\\\\";
        else { out += "\\x"; out.push_back(hex[c >> 4]); out.push_back(hex[c & 15]); }
    }
    if (nextPos) *nextPos = end + 1;
    return true;
}

bool readAbcClasses(const std::string& path, const AbcStructure& s, std::vector<AbcClassInfo>& classes, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (b.size() != s.header.actualSize) { err = "ABC file changed between structural inspection and class decoding"; return false; }
    classes.clear();
    classes.reserve(s.classOffsets.size());
    const uint64_t foreignEnd = uint64_t(s.header.foreignOff) + s.header.foreignSize;
    for (size_t i = 0; i < s.classOffsets.size(); ++i) {
        AbcClassInfo info;
        info.offset = s.classOffsets[i];
        info.foreign = s.header.foreignSize != 0 && info.offset >= s.header.foreignOff && info.offset < foreignEnd;
        if (!readAbcStringAt(b, info.offset, info.name, err)) {
            err = "class index entry " + std::to_string(i) + " at offset " + std::to_string(info.offset) + ": " + err;
            return false;
        }
        classes.push_back(std::move(info));
    }
    return true;
}

bool readAbcClassMetadata(const std::string& path, const AbcStructure& s,
                          std::vector<AbcClassMetadata>& classes, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (b.size() != s.header.actualSize) {
        err = "ABC file changed between structural inspection and class metadata decoding";
        return false;
    }
    classes.clear();
    classes.reserve(s.classOffsets.size());
    const uint64_t foreignEnd = uint64_t(s.header.foreignOff) + s.header.foreignSize;
    for (size_t i = 0; i < s.classOffsets.size(); ++i) {
        AbcClassMetadata meta;
        meta.identity.offset = s.classOffsets[i];
        meta.identity.foreign = s.header.foreignSize != 0 &&
            meta.identity.offset >= s.header.foreignOff && meta.identity.offset < foreignEnd;
        size_t pos = 0;
        if (!readAbcStringAt(b, meta.identity.offset, meta.identity.name, err, &pos)) {
            err = "class index entry " + std::to_string(i) + ": " + err;
            return false;
        }
        // Both the legacy Panda Class and current ArkTS Class begin with a
        // four-byte superclass/reserved slot after the name string.
        if (pos > b.size() || b.size() - pos < 4) {
            err = "class index entry " + std::to_string(i) + ": truncated class link/reserved field";
            return false;
        }
        meta.classLinkOrReserved = u32(b.data() + pos);
        pos += 4;
        if (!readUleb(b, pos, meta.accessFlags, err) ||
            !readUleb(b, pos, meta.fieldCount, err) ||
            !readUleb(b, pos, meta.methodCount, err)) {
            err = "class index entry " + std::to_string(i) + ": truncated class header: " + err;
            return false;
        }
        if (meta.fieldCount > 1000000U || meta.methodCount > 1000000U) {
            err = "class index entry " + std::to_string(i) + ": field/method count exceeds safety limit";
            return false;
        }
        // Foreign classes are external declarations. Their class record layout
        // may differ after the common name/link prefix; only report their prefix.
        classes.push_back(std::move(meta));
    }
    return true;
}


static bool readSleb(const std::vector<uint8_t>& b, size_t& pos, int32_t& value, std::string& err) {
    uint32_t result = 0; unsigned shift = 0; uint8_t byte = 0;
    for (unsigned i = 0; i < 5; ++i) {
        if (pos >= b.size()) { err = "truncated SLEB128 value"; return false; }
        byte = b[pos++]; result |= uint32_t(byte & 0x7fU) << shift; shift += 7;
        if ((byte & 0x80U) == 0) {
            if (shift < 32 && (byte & 0x40U)) result |= (~uint32_t(0)) << shift;
            value = static_cast<int32_t>(result); return true;
        }
    }
    err = "SLEB128 value is too long"; return false;
}

static bool skipTaggedList(const std::vector<uint8_t>& b, size_t& pos, const char* kind,
                           uint32_t& count, std::string& err, uint32_t* codeOffset = nullptr) {
    count = 0; int previous = -1;
    for (uint32_t n = 0; n < 1000000U; ++n) {
        if (pos >= b.size()) { err = std::string("truncated ") + kind + " tagged-value list"; return false; }
        const uint8_t tag = b[pos++];
        if (tag == 0) return true;
        if (tag < previous) { err = std::string(kind) + " tagged values are not in ascending tag order"; return false; }
        previous = tag; ++count;
        size_t fixed = 0;
        if (std::string(kind) == "class") {
            if (tag == 1) { uint32_t interfaces=0; if(!readUleb(b,pos,interfaces,err)) return false; if(interfaces > 65536U || interfaces > (b.size()-pos)/2U) {err="class interface list exceeds file bounds or index limit";return false;} pos += size_t(interfaces)*2U; continue; }
            if (tag == 2) fixed=1;
            else if (tag >= 3 && tag <= 7) fixed=4;
            else { err="unsupported class tagged-value tag " + std::to_string(tag); return false; }
        } else if (std::string(kind) == "field") {
            if (tag == 1) { int32_t ignored=0; if(!readSleb(b,pos,ignored,err)) return false; continue; }
            if (tag >= 2 && tag <= 6) fixed=4;
            else { err="unsupported field tagged-value tag " + std::to_string(tag); return false; }
        } else {
            if (tag == 1 || (tag >= 3 && tag <= 9)) fixed=4;
            else if (tag == 2) fixed=1;
            else { err="unsupported method tagged-value tag " + std::to_string(tag); return false; }
        }
        if (fixed > b.size()-pos) { err = std::string("truncated ") + kind + " tagged-value payload"; return false; }
        if (std::string(kind) == "method" && tag == 1 && codeOffset) {
            if (*codeOffset != 0) { err = "method contains duplicate CODE tagged values"; return false; }
            *codeOffset = u32(b.data() + pos);
        }
        pos += fixed;
    }
    err = std::string(kind) + " tagged-value list exceeds safety limit"; return false;
}

bool readAbcMembers(const std::string& path, const AbcStructure& s,
                    std::vector<AbcMemberInfo>& members, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (b.size() != s.header.actualSize) { err = "ABC file changed between structural inspection and member decoding"; return false; }
    members.clear();
    const uint64_t foreignEnd = uint64_t(s.header.foreignOff) + s.header.foreignSize;
    for (size_t ci = 0; ci < s.classOffsets.size(); ++ci) {
        const uint32_t classOff = s.classOffsets[ci];
        std::string className; size_t pos = 0;
        if (!readAbcStringAt(b, classOff, className, err, &pos)) { err = "class " + std::to_string(ci) + ": " + err; return false; }
        if (pos > b.size() || b.size()-pos < 4) { err = "class " + std::to_string(ci) + ": truncated superclass offset"; return false; }
        pos += 4;
        uint32_t flags=0, fields=0, methods=0;
        if (!readUleb(b,pos,flags,err) || !readUleb(b,pos,fields,err) || !readUleb(b,pos,methods,err)) {
            err = "class " + std::to_string(ci) + ": truncated class header: " + err; return false;
        }
        if (fields > 1000000U || methods > 1000000U) { err = "class " + std::to_string(ci) + ": field/method count exceeds safety limit"; return false; }
        uint32_t classTags=0;
        if (!skipTaggedList(b,pos,"class",classTags,err)) { err = "class " + std::to_string(ci) + ": " + err; return false; }
        const AbcRegion* classRegion = nullptr;
        for (const auto& candidate : s.regions) {
            if (classOff >= candidate.startOff && classOff < candidate.endOff) { classRegion = &candidate; break; }
        }
        for (uint32_t fi=0; fi<fields; ++fi) {
            const size_t recordStart=pos;
            if (pos > b.size() || b.size()-pos < 8) { err="class " + std::to_string(ci) + ": truncated field record header"; return false; }
            const uint16_t owner=uint16_t(b[pos]) | (uint16_t(b[pos+1])<<8);
            const uint16_t type=uint16_t(b[pos+2]) | (uint16_t(b[pos+3])<<8);
            const uint32_t nameOff=u32(b.data()+pos+4); pos += 8;
            if (classRegion && (owner >= classRegion->classCount || type >= classRegion->classCount)) {
                err = "class " + std::to_string(ci) + " field " + std::to_string(fi) + ": owner/type index exceeds the class-region index"; return false;
            }
            std::string name; if(!readAbcStringAt(b,nameOff,name,err)) {err="class " + std::to_string(ci) + " field " + std::to_string(fi) + ": " + err;return false;}
            uint32_t access=0; if(!readUleb(b,pos,access,err)) {err="truncated field access flags: " + err;return false;}
            uint32_t tags=0; if(!skipTaggedList(b,pos,"field",tags,err)) {err="class " + std::to_string(ci) + " field " + std::to_string(fi) + ": " + err;return false;}
            AbcMemberInfo m; m.method=false; m.classIndex=ci; m.className=className; m.name=name; m.recordOffset=static_cast<uint32_t>(recordStart); m.ownerIndex=owner; m.typeOrProtoIndex=type; m.accessFlags=access; m.taggedValueCount=tags; m.foreignClass=(s.header.foreignSize && classOff>=s.header.foreignOff && classOff<foreignEnd); members.push_back(std::move(m));
        }
        for (uint32_t mi=0; mi<methods; ++mi) {
            const size_t recordStart=pos;
            if (pos > b.size() || b.size()-pos < 8) { err="class " + std::to_string(ci) + ": truncated method record header"; return false; }
            const uint16_t owner=uint16_t(b[pos]) | (uint16_t(b[pos+1])<<8);
            const uint16_t proto=uint16_t(b[pos+2]) | (uint16_t(b[pos+3])<<8);
            const uint32_t nameOff=u32(b.data()+pos+4); pos += 8;
            if (classRegion && owner >= classRegion->classCount) {
                err = "class " + std::to_string(ci) + " method " + std::to_string(mi) + ": owner index exceeds the class-region index"; return false;
            }
            if (classRegion && !s.header.modernIndexLayout && proto >= classRegion->protoCount) {
                err = "class " + std::to_string(ci) + " method " + std::to_string(mi) + ": prototype index exceeds the proto-region index"; return false;
            }
            std::string name; if(!readAbcStringAt(b,nameOff,name,err)) {err="class " + std::to_string(ci) + " method " + std::to_string(mi) + ": " + err;return false;}
            uint32_t access=0; if(!readUleb(b,pos,access,err)) {err="truncated method access flags: " + err;return false;}
            uint32_t tags=0, codeOffset=0; if(!skipTaggedList(b,pos,"method",tags,err,&codeOffset)) {err="class " + std::to_string(ci) + " method " + std::to_string(mi) + ": " + err;return false;}
            AbcMemberInfo m; m.method=true; m.hasCode=codeOffset!=0; m.codeOffset=codeOffset; m.classIndex=ci; m.className=className; m.name=name; m.recordOffset=static_cast<uint32_t>(recordStart); m.ownerIndex=owner; m.typeOrProtoIndex=proto; m.accessFlags=access; m.taggedValueCount=tags; m.foreignClass=(s.header.foreignSize && classOff>=s.header.foreignOff && classOff<foreignEnd); members.push_back(std::move(m));
        }
    }
    return true;
}


bool readAbcCodeItems(const std::string& path, const AbcStructure& s,
                      const std::vector<AbcMemberInfo>& members,
                      std::vector<AbcCodeItemInfo>& items, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (b.size() != s.header.actualSize) { err = "ABC file changed between inspection and code-item discovery"; return false; }
    items.clear();
    for (const auto& m : members) {
        if (!m.method || !m.hasCode) continue;
        if (m.codeOffset < ABC_HEADER_SIZE || m.codeOffset >= b.size()) {
            err = "method " + m.className + "." + m.name + ": CODE offset is outside file bounds"; return false;
        }
        const AbcRegion* region = nullptr;
        for (const auto& r : s.regions) if (m.codeOffset >= r.startOff && m.codeOffset < r.endOff) { region = &r; break; }
        if (!region) { err = "method " + m.className + "." + m.name + ": CODE offset is not inside a declared index region"; return false; }
        size_t pos = m.codeOffset;
        AbcCodeItemInfo item; item.classIndex = m.classIndex; item.className = m.className;
        item.methodName = m.name; item.methodRecordOffset = m.recordOffset; item.codeOffset = m.codeOffset;
        if (!readUleb(b, pos, item.numVregs, err) || !readUleb(b, pos, item.numArgs, err) ||
            !readUleb(b, pos, item.codeSize, err) || !readUleb(b, pos, item.triesSize, err)) {
            err = "method " + m.className + "." + m.name + ": invalid Code header: " + err; return false;
        }
        if (item.numVregs > 65536U || item.numArgs > 65536U || item.triesSize > 100000U) {
            err = "method " + m.className + "." + m.name + ": Code metadata exceeds safety limits"; return false;
        }
        item.instructionsOffset = static_cast<uint32_t>(pos);
        const uint64_t regionRemaining = uint64_t(region->endOff) - pos;
        if (pos > region->endOff || item.codeSize > regionRemaining || item.codeSize > b.size() - pos) {
            err = "method " + m.className + "." + m.name + ": instruction byte range exceeds its region/file bounds"; return false;
        }
        // M7.2 discovers the instruction span only. TryBlock payloads are intentionally
        // not traversed until a separately specified bounded decoder is implemented.
        items.push_back(std::move(item));
    }
    return true;
}


static uint32_t read32le(const uint8_t* p) { return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24); }
static uint64_t read64le(const uint8_t* p) { return uint64_t(read32le(p)) | (uint64_t(read32le(p + 4)) << 32); }

bool decodeAbcInstructions(const std::string& path, uint32_t offset, uint32_t length,
                           std::vector<AbcInstructionInfo>& instructions, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (offset < ABC_HEADER_SIZE || offset > b.size() || length > b.size() - offset) {
        err = "bytecode window is outside file bounds"; return false;
    }
    instructions.clear();
    size_t pos = offset;
    const size_t end = size_t(offset) + length;
    auto need = [&](size_t n, const char* name) -> bool {
        if (n > end - pos) { err = std::string("truncated ") + name + " instruction at offset " + std::to_string(pos); return false; }
        return true;
    };
    while (pos < end) {
        const size_t start = pos;
        uint8_t prefix = 0;
        uint8_t op = b[pos++];
        if (op == 0xfd || op == 0xfc || op == 0xfb || op == 0xfe) {
            prefix = op;
            if (pos >= end) { err = "truncated prefixed instruction at offset " + std::to_string(start); return false; }
            op = b[pos++];
            // API 12 / ABC 12.0.6.0 ISA: callruntime.isfalse is
            // FB 14 imm8. Keep other prefix forms rejected until their
            // individual operand formats are implemented.
            if (prefix == 0xfb && op == 0x14) {
                if (pos >= end) { err = "truncated callruntime.isfalse immediate at offset " + std::to_string(start); return false; }
                AbcInstructionInfo pref; pref.offset=static_cast<uint32_t>(start); pref.opcode=op; pref.prefix=prefix;
                pref.mnemonic="callruntime.isfalse"; pref.operands="ic="+std::to_string(b[pos++]);
                pref.size=static_cast<uint32_t>(pos-start);
                for(size_t i=start;i<pos;++i){ if(i>start) pref.rawBytes+=' '; static const char hx[]="0123456789abcdef"; pref.rawBytes.push_back(hx[b[i]>>4]); pref.rawBytes.push_back(hx[b[i]&15]); }
                instructions.push_back(std::move(pref));
                continue;
            }
            // API 12 / ABC 12.0.6.0 throw-prefix instructions used by the
            // real Calc_Demo MainAbility callbacks. The prefix byte is FE;
            // the following opcode selects the operand layout.
            if (prefix == 0xfe && (op == 0x09 || op == 0x07)) {
                AbcInstructionInfo pref;
                pref.offset = static_cast<uint32_t>(start);
                pref.opcode = op;
                pref.prefix = prefix;
                if (op == 0x09) {
                    if (!need(2, "throw.undefinedifholewithname string-id")) return false;
                    const uint16_t id = static_cast<uint16_t>(b[pos]) |
                                        (static_cast<uint16_t>(b[pos + 1]) << 8);
                    pos += 2;
                    pref.mnemonic = "throw.undefinedifholewithname";
                    pref.operands = "@" + std::to_string(id);
                } else {
                    if (!need(1, "throw.ifsupernotcorrectcall error-type")) return false;
                    pref.mnemonic = "throw.ifsupernotcorrectcall";
                    pref.operands = "+" + std::to_string(b[pos++]);
                }
                pref.size = static_cast<uint32_t>(pos - start);
                for (size_t i = start; i < pos; ++i) {
                    if (i > start) pref.rawBytes += ' ';
                    static const char hx[] = "0123456789abcdef";
                    pref.rawBytes.push_back(hx[b[i] >> 4]);
                    pref.rawBytes.push_back(hx[b[i] & 15]);
                }
                instructions.push_back(std::move(pref));
                continue;
            }
            const char* pn = prefix == 0xfd ? "wide" : prefix == 0xfc ? "deprecated" : prefix == 0xfb ? "callruntime" : "throw";
            err = std::string("recognized ") + pn + " prefix but prefixed opcode 0x";
            static const char hex[] = "0123456789abcdef";
            err.push_back(hex[op >> 4]); err.push_back(hex[op & 15]);
            err += " is outside the M7.3 supported decoder subset";
            return false;
        }
        AbcInstructionInfo ins; ins.offset = static_cast<uint32_t>(start); ins.opcode = op;
        ins.prefix = prefix;
        auto imm8 = [&]() { uint8_t v=b[pos]; ++pos; return unsigned(v); };
        auto reg8 = [&]() { return imm8(); };
        switch (op) {
            case 0x00: ins.mnemonic="ldundefined"; break;
            case 0x01: ins.mnemonic="ldnull"; break;
            case 0x02: ins.mnemonic="ldtrue"; break;
            case 0x03: ins.mnemonic="ldfalse"; break;
            case 0x04: ins.mnemonic="createemptyobject"; break;
            case 0x05: {
                if (!need(1, "createemptyarray inline-cache operand")) return false;
                ins.mnemonic="createemptyarray"; ins.operands="ic="+std::to_string(imm8()); break;
            }
            case 0xae: ins.mnemonic="asyncfunctionenter"; break;
            case 0x35: {
                // defineclasswithbuffer RR, @method, @literal, +argc, vParent
                if (!need(8, "defineclasswithbuffer operands")) return false;
                const unsigned ic = imm8();
                const uint16_t method = static_cast<uint16_t>(b[pos]) |
                                        (static_cast<uint16_t>(b[pos + 1]) << 8);
                pos += 2;
                const uint16_t literal = static_cast<uint16_t>(b[pos]) |
                                         (static_cast<uint16_t>(b[pos + 1]) << 8);
                pos += 2;
                const uint16_t argc = static_cast<uint16_t>(b[pos]) |
                                      (static_cast<uint16_t>(b[pos + 1]) << 8);
                pos += 2;
                const unsigned parent = imm8();
                ins.mnemonic = "defineclasswithbuffer";
                ins.operands = "ic=" + std::to_string(ic) + ", method=" +
                    std::to_string(method) + ", literal=" + std::to_string(literal) +
                    ", argc=" + std::to_string(argc) + ", parent=v" + std::to_string(parent);
                break;
            }
            case 0xb9: {
                // supercallspread RR, vAA
                if (!need(2, "supercallspread operands")) return false;
                const unsigned ic = imm8();
                const unsigned args = reg8();
                ins.mnemonic = "supercallspread";
                ins.operands = "ic=" + std::to_string(ic) + ", v" + std::to_string(args);
                break;
            }
            case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e:
            case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13:
            case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
            case 0x19: case 0x1a: case 0x1b: {
                static const char* names[] = {"add2","sub2","mul2","div2","mod2","eq","noteq","less","lesseq","greater","greatereq","shl2","shr2","ashr2","and2","or2","xor2","exp"};
                if (!need(2, "binary operation operands")) return false;
                ins.mnemonic = names[op - 0x0a];
                unsigned slot=imm8(), reg=reg8();
                ins.operands="ic="+std::to_string(slot)+", v"+std::to_string(reg); break;
            }
            case 0x07: {
                if (!need(3, "createobjectwithbuffer operands")) return false;
                unsigned slot=imm8(); unsigned id=unsigned(b[pos]) | (unsigned(b[pos+1]) << 8); pos+=2;
                ins.mnemonic="createobjectwithbuffer";
                ins.operands="ic="+std::to_string(slot)+", literal="+std::to_string(id); break;
            }
            case 0x09: case 0x7b: case 0x7c: case 0x7d: case 0x7e: case 0xcf: {
                if (!need(1, "8-bit immediate")) return false;
                unsigned value=imm8();
                if (op == 0x09) ins.mnemonic = "newlexenv";
                else if (op == 0x7b) ins.mnemonic = "getmodulenamespace";
                else if (op == 0x7c) ins.mnemonic = "stmodulevar";
                else if (op == 0x7d) ins.mnemonic = "ldlocalmodulevar";
                else if (op == 0x7e) ins.mnemonic = "ldexternalmodulevar";
                else ins.mnemonic = "copyrestargs";
                ins.operands=std::to_string(value); break;
            }
            case 0x3c: {
                if (!need(1, "packed lexical environment operands")) return false;
                unsigned packed=imm8();
                ins.mnemonic="ldlexvar";
                ins.operands="level="+std::to_string(packed & 0x0f)+", slot="+std::to_string(packed >> 4); break;
            }
            case 0x3d: {
                if (!need(1, "packed lexical environment operands")) return false;
                unsigned packed=imm8();
                ins.mnemonic="stlexvar";
                ins.operands="level="+std::to_string(packed & 0x0f)+", slot="+std::to_string(packed >> 4); break;
            }
            case 0x3e: {
                if (!need(2, "string constant index")) return false;
                unsigned id=unsigned(b[pos]) | (unsigned(b[pos+1]) << 8); pos+=2;
                ins.mnemonic="lda.str"; ins.operands="string="+std::to_string(id); break;
            }
            case 0x2d: case 0x2e: case 0x2f: case 0x30: {
                // Ark callthisN includes the receiver plus N explicit arguments.
                const unsigned count=op-0x2c;
                if (!need(1+count, "callthis operands")) return false;
                unsigned slot=imm8(); ins.mnemonic=op==0x2d?"callthis0":op==0x2e?"callthis1":op==0x2f?"callthis2":"callthis3";
                ins.operands="ic="+std::to_string(slot);
                for(unsigned n=0;n<count;++n) ins.operands+=", v"+std::to_string(reg8());
                break;
            }
            case 0x31: {
                if (!need(3, "callthisrange operands")) return false;
                unsigned slot=imm8(), count=imm8(), first=reg8(); ins.mnemonic="callthisrange";
                ins.operands="ic="+std::to_string(slot)+", count="+std::to_string(count)+", first=v"+std::to_string(first); break;
            }
            case 0xdc: {
                if (!need(4, "definepropertybyname operands")) return false;
                unsigned slot=imm8(); unsigned id=unsigned(b[pos]) | (unsigned(b[pos+1]) << 8); pos+=2;
                unsigned reg=reg8(); ins.mnemonic="definepropertybyname";
                ins.operands="ic="+std::to_string(slot)+", string="+std::to_string(id)+", v"+std::to_string(reg); break;
            }
            case 0x27: {
                if (!need(2, "strictnoteq operands")) return false;
                unsigned slot=imm8(), reg=reg8(); ins.mnemonic="strictnoteq";
                ins.operands="ic="+std::to_string(slot)+", v"+std::to_string(reg); break;
            }
            case 0x3f: case 0x42: {
                if (!need(3, "inline-cache and constant-pool operands")) return false;
                unsigned slot=imm8(); unsigned id=unsigned(b[pos]) | (unsigned(b[pos+1]) << 8); pos+=2;
                ins.mnemonic=op==0x3f?"tryldglobalbyname":"ldobjbyname";
                ins.operands="ic="+std::to_string(slot)+", string="+std::to_string(id); break;
            }
            case 0x1f: case 0x20: case 0x21: case 0x22: {
                if (!need(1, "unary reserved operand")) return false;
                ins.mnemonic = op == 0x1f ? "neg" : op == 0x20 ? "not" : op == 0x21 ? "inc" : "dec";
                ins.operands = "rr=" + std::to_string(imm8()); break;
            }
            case 0x23: ins.mnemonic="istrue"; break;
            case 0x24: ins.mnemonic="isfalse"; break;
            case 0x29: {
                if (!need(1,"callarg0 reserved operand")) return false;
                ins.mnemonic="callarg0"; ins.operands="rr="+std::to_string(imm8()); break;
            }
            case 0x2a: {
                if (!need(2,"callarg1 operands")) return false;
                unsigned rr=imm8(), a=reg8(); ins.mnemonic="callarg1";
                ins.operands="rr="+std::to_string(rr)+", v"+std::to_string(a); break;
            }
            case 0x2b: case 0x2c: {
                const unsigned count=op==0x2b?2:3;
                if (!need(1+count,"callargs operands")) return false;
                unsigned rr=imm8(); ins.mnemonic=op==0x2b?"callargs2":"callargs3";
                ins.operands="rr="+std::to_string(rr);
                for(unsigned n=0;n<count;++n) ins.operands+=", v"+std::to_string(reg8());
                break;
            }
            case 0x73: {
                if (!need(3,"callrange operands")) return false;
                unsigned rr=imm8(), count=imm8(), first=reg8(); ins.mnemonic="callrange";
                ins.operands="rr="+std::to_string(rr)+", count="+std::to_string(count)+", first=v"+std::to_string(first); break;
            }
            case 0x33: {
                if (!need(4, "definefunc short operands")) return false;
                unsigned slot=imm8(); unsigned id=unsigned(b[pos])|(unsigned(b[pos+1])<<8); pos+=2;
                unsigned argc=imm8(); ins.mnemonic="definefunc";
                ins.operands="ic="+std::to_string(slot)+", method="+std::to_string(id)+", argc="+std::to_string(argc); break;
            }
            case 0x74: {
                if (!need(5,"definefunc operands")) return false;
                unsigned rr=unsigned(b[pos])|(unsigned(b[pos+1])<<8); pos+=2;
                unsigned id=unsigned(b[pos])|(unsigned(b[pos+1])<<8); pos+=2;
                unsigned argc=imm8(); ins.mnemonic="definefunc";
                ins.operands="rr="+std::to_string(rr)+", method="+std::to_string(id)+", argc="+std::to_string(argc); break;
            }
            case 0x4d: case 0x4f: case 0x51: {
                if (!need(1, "signed branch8")) return false;
                const int8_t delta = static_cast<int8_t>(b[pos++]);
                ins.mnemonic = op == 0x4d ? "jmp" : op == 0x4f ? "jeqz" : "jnez";
                ins.operands = std::to_string(static_cast<int>(delta)); break;
            }
            case 0x4e: case 0x50: case 0x9b: {
                if (!need(2, "signed branch16")) return false;
                const int16_t delta = static_cast<int16_t>(uint16_t(b[pos]) | (uint16_t(b[pos+1]) << 8)); pos += 2;
                ins.mnemonic = op == 0x4e ? "jmp" : op == 0x50 ? "jeqz" : "jnez";
                ins.operands = std::to_string(static_cast<int>(delta)); break;
            }
            case 0x98: case 0x9a: case 0x9c: {
                if (!need(4, "signed branch32")) return false;
                const int32_t delta = static_cast<int32_t>(read32le(b.data()+pos)); pos += 4;
                ins.mnemonic = op == 0x98 ? "jmp" : op == 0x9a ? "jeqz" : "jnez";
                ins.operands = std::to_string(delta); break;
            }
            case 0x44: {
                if (!need(1,"packed-register")) return false;
                unsigned v=imm8(); ins.mnemonic="mov";
                ins.operands="v"+std::to_string(v & 0x0f)+", v"+std::to_string(v >> 4); break;
            }
            case 0x45: {
                if (!need(2,"register-pair")) return false;
                unsigned a=reg8(), c=reg8(); ins.mnemonic="mov";
                ins.operands="v"+std::to_string(a)+", v"+std::to_string(c); break;
            }
            case 0x60: case 0x61: {
                if (!need(1,"register")) return false;
                unsigned r=reg8(); ins.mnemonic=op==0x60?"lda":"sta"; ins.operands="v"+std::to_string(r); break;
            }
            case 0x62: {
                if (!need(4,"i32 immediate")) return false;
                int32_t v=static_cast<int32_t>(read32le(b.data()+pos)); pos+=4;
                ins.mnemonic="ldai"; ins.operands=std::to_string(v); break;
            }
            case 0x63: {
                if (!need(8,"f64 immediate")) return false;
                uint64_t bits=read64le(b.data()+pos); pos+=8;
                ins.mnemonic="fldai"; char buf[32]; std::snprintf(buf,sizeof(buf),"0x%016llx",static_cast<unsigned long long>(bits)); ins.operands=buf; break;
            }
            case 0x64: ins.mnemonic="return"; break;
            case 0x65: ins.mnemonic="returnundefined"; break;
            case 0xd5: ins.mnemonic="nop"; break;
            default: {
                err = "unsupported or unknown opcode 0x";
                static const char hex[]="0123456789abcdef"; err.push_back(hex[op>>4]); err.push_back(hex[op&15]);
                err += " at offset "+std::to_string(start)+" (not decoded; ISA/version profile required)";
                return false;
            }
        }
        ins.size=static_cast<uint32_t>(pos-start);
        for(size_t i=start;i<pos;++i){ if(i>start) ins.rawBytes+=' '; static const char hex[]="0123456789abcdef"; ins.rawBytes.push_back(hex[b[i]>>4]); ins.rawBytes.push_back(hex[b[i]&15]); }
        instructions.push_back(std::move(ins));
    }
    return true;
}


bool validateAbcBytecodeWindow(const std::string& path, uint32_t offset, uint32_t length,
                               uint32_t numVregs, std::vector<AbcInstructionInfo>& instructions,
                               std::string& err, uint32_t numArgs) {
    if (length == 0) { err = "method code_size must be greater than zero"; return false; }
    if (numVregs > 65536U || numArgs > 65536U || uint64_t(numVregs) + numArgs > 65536U) { err = "combined local and argument register count exceeds the 16-bit register index space"; return false; }
    const uint32_t registerLimit = numVregs + numArgs;
    if (!decodeAbcInstructions(path, offset, length, instructions, err)) return false;
    if (instructions.empty()) { err = "method contains no decoded instructions"; return false; }
    auto check = [&](uint32_t reg, uint32_t at) -> bool {
        if (reg >= registerLimit) {
            err = "register v" + std::to_string(reg) + " at instruction offset " +
                  std::to_string(at) + " is outside register limit (num_vregs=" + std::to_string(numVregs) + ", num_args=" + std::to_string(numArgs) + ")";
            return false;
        }
        return true;
    };
    for (const auto& ins : instructions) {
        // Prefixed opcodes reuse numeric opcode values from the unprefixed ISA.
        // Their operand validation must be selected by the prefix namespace.
        if (ins.prefix != 0) continue;
        switch (ins.opcode) {
            case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e:
            case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13:
            case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
            case 0x19: case 0x1a: case 0x1b: case 0x27: {
                const size_t comma = ins.operands.find(", v");
                if (comma == std::string::npos) { err = "internal operand metadata missing"; return false; }
                const uint32_t reg = static_cast<uint32_t>(std::stoul(ins.operands.substr(comma + 3)));
                if (!check(reg, ins.offset)) return false;
                break;
            }
            case 0x2d: case 0x2e: case 0x2f: case 0x30: {
                size_t at=ins.operands.find(", v");
                while(at!=std::string::npos){
                    size_t begin=at+3, finish=ins.operands.find(", v",begin);
                    const uint32_t reg=static_cast<uint32_t>(std::stoul(ins.operands.substr(begin,finish-begin)));
                    if(!check(reg,ins.offset)) return false;
                    at=finish;
                }
                break;
            }
            case 0x31: case 0x73: {
                const size_t countAt=ins.operands.find("count=");
                const size_t firstAt=ins.operands.find("first=v");
                if(countAt==std::string::npos || firstAt==std::string::npos) { err="internal register-range metadata missing"; return false; }
                const uint32_t count=static_cast<uint32_t>(std::stoul(ins.operands.substr(countAt+6)));
                const uint32_t first=static_cast<uint32_t>(std::stoul(ins.operands.substr(firstAt+7)));
                if(count > registerLimit || first > registerLimit || count > registerLimit-first) {
                    err="register range v"+std::to_string(first)+"..v"+(count?std::to_string(first+count-1):std::to_string(first))+" at instruction offset "+std::to_string(ins.offset)+" exceeds register limit="+std::to_string(registerLimit);
                    return false;
                }
                break;
            }
            case 0x35: {
                const size_t at = ins.operands.find("parent=v");
                if (at == std::string::npos) { err = "internal class-parent operand metadata missing"; return false; }
                const uint32_t reg = static_cast<uint32_t>(std::stoul(ins.operands.substr(at + 8)));
                if (!check(reg, ins.offset)) return false;
                break;
            }
            case 0xb9: {
                const size_t at = ins.operands.find(", v");
                if (at == std::string::npos) { err = "internal spread-argument operand metadata missing"; return false; }
                const uint32_t reg = static_cast<uint32_t>(std::stoul(ins.operands.substr(at + 3)));
                if (!check(reg, ins.offset)) return false;
                break;
            }
            case 0x44: {
                const size_t comma = ins.operands.find(", v");
                if (comma == std::string::npos) { err = "internal operand metadata missing"; return false; }
                const uint32_t a = static_cast<uint32_t>(std::stoul(ins.operands.substr(1, comma - 1)));
                const uint32_t c = static_cast<uint32_t>(std::stoul(ins.operands.substr(comma + 3)));
                if (!check(a, ins.offset) || !check(c, ins.offset)) return false;
                break;
            }
            case 0x45: {
                const size_t comma = ins.operands.find(", v");
                if (comma == std::string::npos) { err = "internal operand metadata missing"; return false; }
                const uint32_t a = static_cast<uint32_t>(std::stoul(ins.operands.substr(1, comma - 1)));
                const uint32_t c = static_cast<uint32_t>(std::stoul(ins.operands.substr(comma + 3)));
                if (!check(a, ins.offset) || !check(c, ins.offset)) return false;
                break;
            }
            case 0x60: case 0x61: {
                const uint32_t reg = static_cast<uint32_t>(std::stoul(ins.operands.substr(1)));
                if (!check(reg, ins.offset)) return false;
                break;
            }
            default: break;
        }
    }
    // M7.7: branch displacements are relative to the address of the branch opcode.
    // Every target must land on a decoded instruction boundary inside this method.
    for (const auto& ins : instructions) {
        if (ins.opcode == 0x4d || ins.opcode == 0x4e || ins.opcode == 0x4f ||
            ins.opcode == 0x50 || ins.opcode == 0x51 || ins.opcode == 0x98 ||
            ins.opcode == 0x9a || ins.opcode == 0x9b || ins.opcode == 0x9c) {
            char* end = nullptr;
            const long long delta = std::strtoll(ins.operands.c_str(), &end, 10);
            if (!end || end == ins.operands.c_str() || *end) { err = "invalid branch displacement metadata"; return false; }
            const long long target = static_cast<long long>(ins.offset) + delta;
            bool found = false;
            for (const auto& candidate : instructions) if (candidate.offset == target) { found = true; break; }
            if (!found) {
                err = "branch at offset " + std::to_string(ins.offset) + " targets " +
                      std::to_string(target) + ", which is not an instruction boundary inside this method";
                return false;
            }
        }
    }
    return true;
}

bool readAbcLiterals(const std::string& path, uint32_t offset,
                     std::vector<AbcLiteralInfo>& literals, uint32_t& declaredCount,
                     bool& stoppedAtArray, std::string& err) {
    std::vector<uint8_t> b;
    if (!loadFile(path, b, err)) return false;
    if (offset < ABC_HEADER_SIZE || offset > b.size() || b.size() - offset < 4) {
        err = "literal-array offset is outside file bounds or header is truncated"; return false;
    }
    size_t pos = offset;
    declaredCount = u32(b.data() + pos); pos += 4;
    if (declaredCount > 2000000U) { err = "literal count exceeds safety limit"; return false; }
    literals.clear(); stoppedAtArray = false;
    const uint32_t expected = declaredCount / 2U;
    for (uint32_t i = 0; i < expected; ++i) {
        if (pos >= b.size()) { err = "truncated literal tag at element " + std::to_string(i); return false; }
        AbcLiteralInfo item; item.index = i; item.offset = static_cast<uint32_t>(pos); item.tag = b[pos++];
        size_t width = 0;
        switch (item.tag) {
            case 0x00: item.type="BYTE"; width=1; break;
            case 0x01: item.type="BOOL"; width=1; break;
            case 0x02: item.type="INTEGER"; width=4; break;
            case 0x03: item.type="FLOAT"; width=4; break;
            case 0x04: item.type="DOUBLE"; width=8; break;
            case 0x05: item.type="STRING_OFFSET"; width=4; break;
            case 0x06: item.type="METHOD_OFFSET"; width=4; break;
            case 0x07: item.type="GENERATOR_METHOD_OFFSET"; width=4; break;
            case 0x08: item.type="ACCESSOR"; width=1; break;
            case 0x09: item.type="METHOD_AFFILIATE"; width=2; break;
            case 0x16: item.type="ASYNC_GENERATOR_METHOD_OFFSET"; width=4; break;
            case 0x17: item.type="LITERAL_BUFFER_INDEX"; width=4; break;
            case 0x18: item.type="LITERAL_ARRAY_OFFSET"; width=4; break;
            case 0x19: item.type="BUILTIN_TYPE_INDEX"; width=1; break;
            case 0xff: item.type="NULL"; width=1; break;
            case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e:
            case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13:
            case 0x14: case 0x15:
                item.type="ARRAY_PAYLOAD_DESCRIPTOR";
                // The array payload encoding is variable and its exact extent is not
                // safely inferable from this scalar record. Preserve the descriptor and stop.
                if (pos >= b.size()) { err = "truncated array-literal descriptor"; return false; }
                item.rawValue = b[pos++]; item.display = "descriptor=" + std::to_string(item.rawValue);
                literals.push_back(std::move(item)); stoppedAtArray = true;
                return true;
            default:
                err = "unsupported literal tag 0x";
                { char hex[8]; std::snprintf(hex, sizeof(hex), "%02x", item.tag); err += hex; }
                return false;
        }
        if (width > b.size() - pos) { err = "truncated " + item.type + " payload at element " + std::to_string(i); return false; }
        for (size_t j=0; j<width; ++j) item.rawValue |= uint64_t(b[pos+j]) << (8U*j);
        pos += width;
        if (item.type == "STRING_OFFSET") item.display = "offset=" + std::to_string(item.rawValue);
        else if (item.type.find("OFFSET") != std::string::npos || item.type.find("INDEX") != std::string::npos)
            item.display = "value=" + std::to_string(item.rawValue);
        else item.display = "raw=0x" + [&](){ char v[24]; std::snprintf(v,sizeof(v),"%llx",static_cast<unsigned long long>(item.rawValue)); return std::string(v); }();
        literals.push_back(std::move(item));
    }
    return true;
}

std::string abcVersionString(const AbcHeader& h){return std::to_string(h.version[0])+"."+std::to_string(h.version[1])+"."+std::to_string(h.version[2])+"."+std::to_string(h.version[3]);}
}
