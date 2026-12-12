#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace chromo {
struct ZipEntry { std::string name; uint16_t method; uint32_t csize, usize, lho; };
class ZipArchive {
public:
    bool open(const std::string& path, std::string& err);
    const std::vector<ZipEntry>& entries() const { return entries_; }
    const ZipEntry* find(const std::string& name) const;
    bool read(const ZipEntry& e, std::vector<uint8_t>& out, std::string& err) const;
    // Reads only the first n bytes of an entry (stored or deflated).
private:
    std::string path_; std::vector<ZipEntry> entries_;
};
}
