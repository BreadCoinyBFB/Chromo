#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace chromo {
struct TextRenderStats { size_t glyphs = 0; size_t unsupported = 0; size_t lines = 1; };
class FramebufferSurface {
public:
    static constexpr uint32_t kMaxDimension = 16384;
    static constexpr size_t kMaxBytes = 64u * 1024u * 1024u;
    FramebufferSurface(std::string name, uint32_t width, uint32_t height);
    bool valid() const { return valid_; }
    const std::string& error() const { return error_; }
    const std::string& name() const { return name_; }
    uint32_t width() const { return width_; }
    uint32_t height() const { return height_; }
    size_t byteSize() const { return pixels_.size() * sizeof(uint32_t); }
    bool clear(uint32_t rgba);
    bool setPixel(uint32_t x, uint32_t y, uint32_t rgba);
    bool getPixel(uint32_t x, uint32_t y, uint32_t& rgba) const;
    bool fillRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t rgba);
    bool fillRectClipped(int32_t x, int32_t y, int32_t width, int32_t height, uint32_t rgba);
    bool drawLine(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t rgba);
    bool drawCircle(int32_t cx, int32_t cy, uint32_t radius, uint32_t rgba);
    bool fillCircle(int32_t cx, int32_t cy, uint32_t radius, uint32_t rgba);
    bool blendPixel(uint32_t x, uint32_t y, uint32_t rgba);
    bool drawText(int32_t x, int32_t y, const std::string& utf8, uint32_t rgba, uint32_t scale = 1, TextRenderStats* stats = nullptr);
    uint64_t checksum() const;
    size_t nonZeroPixels() const;
private:
    std::string name_;
    uint32_t width_ = 0, height_ = 0;
    bool valid_ = false;
    std::string error_;
    std::vector<uint32_t> pixels_;
};
int cmdSurfaceInspect();
int cmdSurfaceCreate(const std::string& name, const std::string& width, const std::string& height);
int cmdSurfaceDemo();
int cmdSurfaceTextDemo();
}
