#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
namespace chromo {
struct ElfInfo { bool ok = false; bool is64 = false; uint16_t machine = 0; std::string interp; std::string err; };
// Reads the ELF header + PT_INTERP so we can reject glibc/x86 binaries before exec.
inline ElfInfo readElf(const std::string& path) {
    ElfInfo r; FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { r.err = "cannot open"; return r; }
    uint8_t h[64];
    if (std::fread(h, 1, 64, f) != 64 || std::memcmp(h, "\x7f" "ELF", 4) != 0) { std::fclose(f); r.err = "not an ELF file"; return r; }
    r.is64 = h[4] == 2; r.machine = h[18] | (h[19] << 8);
    if (r.is64) {
        uint64_t phoff; std::memcpy(&phoff, h + 32, 8);
        uint16_t phentsize, phnum; std::memcpy(&phentsize, h + 54, 2); std::memcpy(&phnum, h + 56, 2);
        for (int i = 0; i < phnum; ++i) {
            uint8_t ph[56]; std::fseek(f, phoff + (uint64_t)i * phentsize, SEEK_SET);
            if (std::fread(ph, 1, 56, f) != 56) break;
            uint32_t type; std::memcpy(&type, ph, 4);
            if (type == 3) { uint64_t off, sz; std::memcpy(&off, ph + 8, 8); std::memcpy(&sz, ph + 32, 8);
                char b[256] = {0}; if (sz > 255) sz = 255; std::fseek(f, off, SEEK_SET); if (std::fread(b, 1, sz, f)) r.interp = b; break; }
        }
    }
    std::fclose(f); r.ok = true; return r;
}
}
