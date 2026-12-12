#pragma once
#include <cstdint>
#include <string>
namespace chromo {
struct AbcHeader { bool magicOk = false; uint32_t checksum = 0; uint8_t version[4]{}; uint32_t fileSize = 0, actualSize = 0; };
bool readAbcHeader(const std::string& path, AbcHeader& h, std::string& err);
std::string abcVersionString(const AbcHeader& h);
}
