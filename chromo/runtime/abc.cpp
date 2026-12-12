#include "chromo/abc.h"
#include <cstdio>
#include <cstring>
namespace chromo {
// ABC file header (arkcompiler_runtime_core libpandafile): magic[8]="PANDA\0\0\0",
// checksum u32, version[4], file_size u32, ... (little-endian)
bool readAbcHeader(const std::string& path, AbcHeader& h, std::string& err) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { err = "cannot open file"; return false; }
    uint8_t b[20];
    size_t n = std::fread(b, 1, sizeof b, f);
    std::fseek(f, 0, SEEK_END); h.actualSize = (uint32_t)std::ftell(f);
    std::fclose(f);
    if (n < sizeof b) { err = "file too small to be an ABC file"; return false; }
    static const uint8_t magic[8] = {'P','A','N','D','A',0,0,0};
    h.magicOk = std::memcmp(b, magic, 8) == 0;
    if (!h.magicOk) { err = "bad magic: not an Ark bytecode (.abc) file"; return false; }
    h.checksum = b[8] | (b[9] << 8) | (b[10] << 16) | ((uint32_t)b[11] << 24);
    std::memcpy(h.version, b + 12, 4);
    h.fileSize = b[16] | (b[17] << 8) | (b[18] << 16) | ((uint32_t)b[19] << 24);
    if (h.fileSize != h.actualSize) { err = "header file_size does not match actual size (truncated/corrupt)"; return false; }
    return true;
}
std::string abcVersionString(const AbcHeader& h) {
    return std::to_string(h.version[0]) + "." + std::to_string(h.version[1]) + "." + std::to_string(h.version[2]) + "." + std::to_string(h.version[3]);
}
}
