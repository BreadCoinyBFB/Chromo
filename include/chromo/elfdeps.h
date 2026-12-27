#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace chromo {
struct ElfDependencyInfo {
    bool ok = false;
    bool is64 = false;
    uint16_t machine = 0;
    std::string architecture = "unknown";
    std::vector<std::string> needed;
    std::string error;
};

inline uint16_t elfU16(const uint8_t* p) { return uint16_t(p[0]) | (uint16_t(p[1]) << 8); }
inline uint32_t elfU32(const uint8_t* p) { return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24); }
inline uint64_t elfU64(const uint8_t* p) { return uint64_t(elfU32(p)) | (uint64_t(elfU32(p + 4)) << 32); }

inline ElfDependencyInfo inspectElfDependencies(const std::vector<uint8_t>& b) {
    ElfDependencyInfo r;
    if (b.size() < 52 || std::memcmp(b.data(), "\x7f" "ELF", 4) != 0) { r.error = "not an ELF file"; return r; }
    if (b[5] != 1) { r.error = "big-endian ELF is not supported by this inspector"; return r; }
    r.is64 = b[4] == 2;
    if (!r.is64 && b[4] != 1) { r.error = "unknown ELF class"; return r; }
    r.machine = elfU16(&b[18]);
    switch (r.machine) {
        case 3: r.architecture = "x86"; break;
        case 40: r.architecture = "ARM"; break;
        case 62: r.architecture = "x86_64"; break;
        case 183: r.architecture = "AArch64"; break;
        case 243: r.architecture = "RISC-V"; break;
        default: r.architecture = "ELF machine " + std::to_string(r.machine); break;
    }
    const uint64_t phoff = r.is64 ? elfU64(&b[32]) : elfU32(&b[28]);
    const uint16_t phentsize = elfU16(&b[r.is64 ? 54 : 42]);
    const uint16_t phnum = elfU16(&b[r.is64 ? 56 : 44]);
    const size_t minPh = r.is64 ? 56 : 32;
    if (phentsize < minPh || phoff > b.size() || uint64_t(phentsize) * phnum > b.size() - phoff) {
        r.error = "invalid ELF program-header table"; return r;
    }
    struct Load { uint64_t vaddr, memsz, offset, filesz; };
    std::vector<Load> loads;
    uint64_t dynOff = 0, dynSize = 0;
    for (uint16_t i = 0; i < phnum; ++i) {
        const uint8_t* p = b.data() + phoff + uint64_t(i) * phentsize;
        uint32_t type = elfU32(p);
        if (type == 1) {
            Load l;
            if (r.is64) { l.offset=elfU64(p+8); l.vaddr=elfU64(p+16); l.filesz=elfU64(p+32); l.memsz=elfU64(p+40); }
            else { l.offset=elfU32(p+4); l.vaddr=elfU32(p+8); l.filesz=elfU32(p+16); l.memsz=elfU32(p+20); }
            if (l.offset <= b.size() && l.filesz <= b.size() - l.offset) loads.push_back(l);
        } else if (type == 2) {
            if (r.is64) { dynOff=elfU64(p+8); dynSize=elfU64(p+32); }
            else { dynOff=elfU32(p+4); dynSize=elfU32(p+16); }
        }
    }
    if (!dynSize) { r.ok = true; return r; }
    if (dynOff > b.size() || dynSize > b.size() - dynOff) { r.error = "ELF dynamic section is out of bounds"; return r; }
    const size_t ent = r.is64 ? 16 : 8;
    uint64_t strtabVa = 0, strsz = 0;
    std::vector<uint64_t> neededOffsets;
    for (uint64_t off = 0; off + ent <= dynSize; off += ent) {
        const uint8_t* d = b.data() + dynOff + off;
        int64_t tag = r.is64 ? (int64_t)elfU64(d) : (int32_t)elfU32(d);
        uint64_t val = r.is64 ? elfU64(d+8) : elfU32(d+4);
        if (tag == 0) break;
        if (tag == 1) neededOffsets.push_back(val);
        else if (tag == 5) strtabVa = val;
        else if (tag == 10) strsz = val;
    }
    if (neededOffsets.empty()) { r.ok = true; return r; }
    uint64_t strOff = UINT64_MAX;
    for (const auto& l : loads) if (strtabVa >= l.vaddr && strtabVa - l.vaddr < l.filesz) {
        strOff = l.offset + (strtabVa - l.vaddr); break;
    }
    if (strOff == UINT64_MAX || strOff > b.size() || (strsz && strsz > b.size() - strOff)) {
        r.error = "cannot map ELF DT_STRTAB into file"; return r;
    }
    const uint64_t available = strsz ? strsz : b.size() - strOff;
    for (uint64_t no : neededOffsets) {
        if (no >= available) { r.error = "DT_NEEDED string offset is out of bounds"; return r; }
        const char* s = reinterpret_cast<const char*>(b.data() + strOff + no);
        size_t max = static_cast<size_t>(available - no), len = 0;
        while (len < max && s[len]) ++len;
        if (len == max) { r.error = "unterminated DT_NEEDED string"; return r; }
        r.needed.emplace_back(s, len);
    }
    r.ok = true;
    return r;
}
}
