#include "chromo/zip.h"
#include <cstdio>
#include <cstring>
#include <zlib.h>
namespace chromo {
static uint16_t u16(const uint8_t* p) { return p[0] | (p[1] << 8); }
static uint32_t u32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }

bool ZipArchive::open(const std::string& path, std::string& err) {
    path_ = path; entries_.clear();
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { err = "cannot open file"; return false; }
    std::fseek(f, 0, SEEK_END); long sz = std::ftell(f);
    long tail = sz < 70000 ? sz : 70000;
    std::vector<uint8_t> buf(tail);
    std::fseek(f, sz - tail, SEEK_SET);
    if (std::fread(buf.data(), 1, tail, f) != (size_t)tail) { std::fclose(f); err = "read error"; return false; }
    long eocd = -1;
    for (long i = tail - 22; i >= 0; --i) if (u32(&buf[i]) == 0x06054b50) { eocd = i; break; }
    if (eocd < 0) { std::fclose(f); err = "not a ZIP archive (no end-of-central-directory)"; return false; }
    uint16_t n = u16(&buf[eocd + 10]); uint32_t cdSize = u32(&buf[eocd + 12]), cdOff = u32(&buf[eocd + 16]);
    if (n == 0xFFFF || cdOff == 0xFFFFFFFFu) { std::fclose(f); err = "ZIP64 archives are not supported"; return false; }
    if ((long)cdOff + (long)cdSize > sz) { std::fclose(f); err = "corrupt central directory"; return false; }
    std::vector<uint8_t> cd(cdSize);
    std::fseek(f, cdOff, SEEK_SET);
    if (std::fread(cd.data(), 1, cdSize, f) != cdSize) { std::fclose(f); err = "read error"; return false; }
    std::fclose(f);
    size_t p = 0;
    for (int i = 0; i < n; ++i) {
        if (p + 46 > cd.size() || u32(&cd[p]) != 0x02014b50) { err = "corrupt central directory entry"; return false; }
        ZipEntry e; e.method = u16(&cd[p + 10]); e.csize = u32(&cd[p + 20]); e.usize = u32(&cd[p + 24]);
        uint16_t nl = u16(&cd[p + 28]), xl = u16(&cd[p + 30]), cl = u16(&cd[p + 32]);
        e.lho = u32(&cd[p + 42]);
        if (p + 46 + nl > cd.size()) { err = "corrupt entry name"; return false; }
        e.name.assign((const char*)&cd[p + 46], nl);
        entries_.push_back(e); p += 46 + nl + xl + cl;
    }
    return true;
}
const ZipEntry* ZipArchive::find(const std::string& name) const {
    for (auto& e : entries_) if (e.name == name) return &e;
    return nullptr;
}
bool ZipArchive::read(const ZipEntry& e, std::vector<uint8_t>& out, std::string& err) const {
    FILE* f = std::fopen(path_.c_str(), "rb");
    if (!f) { err = "cannot open"; return false; }
    uint8_t lh[30];
    std::fseek(f, e.lho, SEEK_SET);
    if (std::fread(lh, 1, 30, f) != 30 || u32(lh) != 0x04034b50) { std::fclose(f); err = "bad local header"; return false; }
    long data = e.lho + 30 + u16(lh + 26) + u16(lh + 28);
    std::vector<uint8_t> c(e.csize);
    std::fseek(f, data, SEEK_SET);
    if (std::fread(c.data(), 1, e.csize, f) != e.csize) { std::fclose(f); err = "short read"; return false; }
    std::fclose(f);
    if (e.method == 0) { out = c; return true; }
    if (e.method != 8) { err = "unsupported compression method " + std::to_string(e.method); return false; }
    out.assign(e.usize, 0);
    z_stream z; std::memset(&z, 0, sizeof z);
    if (inflateInit2(&z, -15) != Z_OK) { err = "inflateInit failed"; return false; }
    z.next_in = c.data(); z.avail_in = c.size(); z.next_out = out.data(); z.avail_out = out.size();
    int rc = inflate(&z, Z_FINISH); inflateEnd(&z);
    if (rc != Z_STREAM_END) { err = "inflate failed"; return false; }
    return true;
}
}
