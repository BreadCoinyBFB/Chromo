#include "chromo/surface.h"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <new>
#include <utility>
#include <array>

namespace chromo {
namespace {
bool parseDimension(const std::string& text, uint32_t& out) {
    if (text.empty() || text[0] == '-') return false;
    char* end = nullptr; errno = 0;
    unsigned long value = std::strtoul(text.c_str(), &end, 10);
    if (errno || end == text.c_str() || !end || *end || value < 1 || value > FramebufferSurface::kMaxDimension) return false;
    out = static_cast<uint32_t>(value); return true;
}
bool validName(const std::string& s) {
    return !s.empty() && s.size() <= 128 && s.find_first_of("\r\n\t") == std::string::npos;
}
std::array<uint8_t, 5> glyph(uint32_t cp) {
    if (cp >= 'a' && cp <= 'z') cp -= ('a' - 'A');
#define G(a,b,c,d,e) return {{a,b,c,d,e}}
    switch (cp) {
    case ' ': G(0,0,0,0,0); case '!': G(0,0,0x5f,0,0); case '"': G(0x03,0,0x03,0,0);
    case '#': G(0x14,0x7f,0x14,0x7f,0x14); case '$': G(0x24,0x2a,0x7f,0x2a,0x12);
    case '%': G(0x23,0x13,0x08,0x64,0x62); case '&': G(0x36,0x49,0x55,0x22,0x50);
    case '\'': G(0,0x05,0x03,0,0); case '(': G(0,0x1c,0x22,0x41,0);
    case ')': G(0,0x41,0x22,0x1c,0); case '*': G(0x14,0x08,0x3e,0x08,0x14);
    case '+': G(0x08,0x08,0x3e,0x08,0x08); case ',': G(0,0x50,0x30,0,0);
    case '-': G(0x08,0x08,0x08,0x08,0x08); case '.': G(0,0x60,0x60,0,0);
    case '/': G(0x20,0x10,0x08,0x04,0x02); case '0': G(0x3e,0x51,0x49,0x45,0x3e);
    case '1': G(0,0x42,0x7f,0x40,0); case '2': G(0x42,0x61,0x51,0x49,0x46);
    case '3': G(0x21,0x41,0x45,0x4b,0x31); case '4': G(0x18,0x14,0x12,0x7f,0x10);
    case '5': G(0x27,0x45,0x45,0x45,0x39); case '6': G(0x3c,0x4a,0x49,0x49,0x30);
    case '7': G(0x01,0x71,0x09,0x05,0x03); case '8': G(0x36,0x49,0x49,0x49,0x36);
    case '9': G(0x06,0x49,0x49,0x29,0x1e); case ':': G(0,0x36,0x36,0,0);
    case ';': G(0,0x56,0x36,0,0); case '<': G(0x08,0x14,0x22,0x41,0);
    case '=': G(0x14,0x14,0x14,0x14,0x14); case '>': G(0,0x41,0x22,0x14,0x08);
    case '?': G(0x02,0x01,0x51,0x09,0x06); case '@': G(0x32,0x49,0x79,0x41,0x3e);
    case 'A': G(0x7e,0x11,0x11,0x11,0x7e); case 'B': G(0x7f,0x49,0x49,0x49,0x36);
    case 'C': G(0x3e,0x41,0x41,0x41,0x22); case 'D': G(0x7f,0x41,0x41,0x22,0x1c);
    case 'E': G(0x7f,0x49,0x49,0x49,0x41); case 'F': G(0x7f,0x09,0x09,0x09,0x01);
    case 'G': G(0x3e,0x41,0x49,0x49,0x7a); case 'H': G(0x7f,0x08,0x08,0x08,0x7f);
    case 'I': G(0,0x41,0x7f,0x41,0); case 'J': G(0x20,0x40,0x41,0x3f,0x01);
    case 'K': G(0x7f,0x08,0x14,0x22,0x41); case 'L': G(0x7f,0x40,0x40,0x40,0x40);
    case 'M': G(0x7f,0x02,0x0c,0x02,0x7f); case 'N': G(0x7f,0x04,0x08,0x10,0x7f);
    case 'O': G(0x3e,0x41,0x41,0x41,0x3e); case 'P': G(0x7f,0x09,0x09,0x09,0x06);
    case 'Q': G(0x3e,0x41,0x51,0x21,0x5e); case 'R': G(0x7f,0x09,0x19,0x29,0x46);
    case 'S': G(0x46,0x49,0x49,0x49,0x31); case 'T': G(0x01,0x01,0x7f,0x01,0x01);
    case 'U': G(0x3f,0x40,0x40,0x40,0x3f); case 'V': G(0x1f,0x20,0x40,0x20,0x1f);
    case 'W': G(0x3f,0x40,0x38,0x40,0x3f); case 'X': G(0x63,0x14,0x08,0x14,0x63);
    case 'Y': G(0x07,0x08,0x70,0x08,0x07); case 'Z': G(0x61,0x51,0x49,0x45,0x43);
    case '[': G(0,0x7f,0x41,0x41,0); case '\\': G(0x02,0x04,0x08,0x10,0x20);
    case ']': G(0,0x41,0x41,0x7f,0); case '^': G(0x04,0x02,0x01,0x02,0x04);
    case '_': G(0x40,0x40,0x40,0x40,0x40); case '`': G(0,0x01,0x02,0x04,0);
    case '{': G(0x08,0x36,0x41,0x41,0); case '|': G(0,0,0x7f,0,0);
    case '}': G(0,0x41,0x41,0x36,0x08); case '~': G(0x08,0x04,0x08,0x10,0x08);
    default: G(0x02,0x01,0x51,0x09,0x06);
    }
#undef G
}
uint32_t nextCodepoint(const std::string& s, size_t& i) {
    uint8_t c = static_cast<uint8_t>(s[i++]);
    if (c < 0x80) return c;
    unsigned need = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc2 ? 1 : 0;
    if (!need || i + need > s.size()) return 0xfffd;
    uint32_t cp = c & (need == 1 ? 0x1f : need == 2 ? 0x0f : 0x07);
    for (unsigned n=0; n<need; ++n) { uint8_t t=static_cast<uint8_t>(s[i]); if ((t&0xc0)!=0x80) return 0xfffd; ++i; cp=(cp<<6)|(t&0x3f); }
    if ((need==1 && cp<0x80)||(need==2 && cp<0x800)||(need==3 && cp<0x10000)||cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff)) return 0xfffd;
    return cp;
}
}
FramebufferSurface::FramebufferSurface(std::string name, uint32_t width, uint32_t height)
    : name_(std::move(name)), width_(width), height_(height) {
    if (!validName(name_)) { error_ = "surface name must be 1..128 single-line bytes"; return; }
    if (!width_ || !height_ || width_ > kMaxDimension || height_ > kMaxDimension) { error_ = "dimensions must be in range 1..16384"; return; }
    const uint64_t count = static_cast<uint64_t>(width_) * height_;
    if (count > kMaxBytes / sizeof(uint32_t)) { error_ = "surface exceeds 64 MiB framebuffer limit"; return; }
    try { pixels_.assign(static_cast<size_t>(count), 0u); }
    catch (const std::bad_alloc&) { error_ = "framebuffer allocation failed"; return; }
    valid_ = true;
}
bool FramebufferSurface::clear(uint32_t rgba) {
    if (!valid_) return false;
    std::fill(pixels_.begin(), pixels_.end(), rgba); return true;
}
bool FramebufferSurface::setPixel(uint32_t x, uint32_t y, uint32_t rgba) {
    if (!valid_ || x >= width_ || y >= height_) return false;
    pixels_[static_cast<size_t>(y) * width_ + x] = rgba; return true;
}
bool FramebufferSurface::getPixel(uint32_t x, uint32_t y, uint32_t& rgba) const {
    if (!valid_ || x >= width_ || y >= height_) return false;
    rgba = pixels_[static_cast<size_t>(y) * width_ + x]; return true;
}
bool FramebufferSurface::fillRect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t rgba) {
    if (!valid_ || !w || !h || x >= width_ || y >= height_ || w > width_ - x || h > height_ - y) return false;
    for (uint32_t row = y; row < y + h; ++row)
        std::fill(pixels_.begin() + static_cast<size_t>(row) * width_ + x,
                  pixels_.begin() + static_cast<size_t>(row) * width_ + x + w, rgba);
    return true;
}
bool FramebufferSurface::fillRectClipped(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t rgba) {
    if (!valid_ || w <= 0 || h <= 0) return false;
    const int64_t left = std::max<int64_t>(0, x), top = std::max<int64_t>(0, y);
    const int64_t right = std::min<int64_t>(width_, int64_t(x) + w);
    const int64_t bottom = std::min<int64_t>(height_, int64_t(y) + h);
    if (left >= right || top >= bottom) return false;
    for (int64_t row = top; row < bottom; ++row)
        std::fill(pixels_.begin() + static_cast<size_t>(row) * width_ + static_cast<size_t>(left),
                  pixels_.begin() + static_cast<size_t>(row) * width_ + static_cast<size_t>(right), rgba);
    return true;
}
bool FramebufferSurface::drawLine(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint32_t rgba) {
    if (!valid_) return false;
    // Liang-Barsky clipping keeps Bresenham bounded by the framebuffer dimensions.
    double t0 = 0.0, t1 = 1.0;
    const double dx = double(x1) - x0, dy = double(y1) - y0;
    const double p[4] = {-dx, dx, -dy, dy};
    const double q[4] = {double(x0), double(width_ - 1) - x0, double(y0), double(height_ - 1) - y0};
    for (int i = 0; i < 4; ++i) {
        if (p[i] == 0.0) { if (q[i] < 0.0) return false; continue; }
        const double r = q[i] / p[i];
        if (p[i] < 0.0) { if (r > t1) return false; t0 = std::max(t0, r); }
        else { if (r < t0) return false; t1 = std::min(t1, r); }
    }
    int64_t ax = std::llround(x0 + t0 * dx), ay = std::llround(y0 + t0 * dy);
    int64_t bx = std::llround(x0 + t1 * dx), by = std::llround(y0 + t1 * dy);
    ax = std::clamp<int64_t>(ax, 0, width_ - 1); bx = std::clamp<int64_t>(bx, 0, width_ - 1);
    ay = std::clamp<int64_t>(ay, 0, height_ - 1); by = std::clamp<int64_t>(by, 0, height_ - 1);
    int64_t sx = ax < bx ? 1 : -1, sy = ay < by ? 1 : -1;
    int64_t adx = std::llabs(bx - ax), ady = -std::llabs(by - ay), err = adx + ady;
    for (;;) {
        setPixel(static_cast<uint32_t>(ax), static_cast<uint32_t>(ay), rgba);
        if (ax == bx && ay == by) break;
        const int64_t e2 = 2 * err;
        if (e2 >= ady) { err += ady; ax += sx; }
        if (e2 <= adx) { err += adx; ay += sy; }
    }
    return true;
}
bool FramebufferSurface::drawCircle(int32_t cx, int32_t cy, uint32_t radius, uint32_t rgba) {
    if (!valid_ || radius > kMaxDimension) return false;
    int64_t x = radius, y = 0, err = 1 - int64_t(radius);
    while (x >= y) {
        const int64_t pts[8][2] = {{cx+x,cy+y},{cx+y,cy+x},{cx-y,cy+x},{cx-x,cy+y},
                                   {cx-x,cy-y},{cx-y,cy-x},{cx+y,cy-x},{cx+x,cy-y}};
        for (const auto& pt : pts) if (pt[0] >= 0 && pt[1] >= 0 && pt[0] < width_ && pt[1] < height_)
            setPixel(static_cast<uint32_t>(pt[0]), static_cast<uint32_t>(pt[1]), rgba);
        ++y;
        if (err < 0) err += 2 * y + 1;
        else { --x; err += 2 * (y - x) + 1; }
    }
    return true;
}
bool FramebufferSurface::fillCircle(int32_t cx, int32_t cy, uint32_t radius, uint32_t rgba) {
    if (!valid_ || radius > kMaxDimension) return false;
    const int64_t rr = int64_t(radius) * radius;
    const int64_t top = std::max<int64_t>(0, int64_t(cy) - radius);
    const int64_t bottom = std::min<int64_t>(height_ - 1, int64_t(cy) + radius);
    if (top > bottom || int64_t(cx) + radius < 0 || int64_t(cx) - radius >= width_) return false;
    for (int64_t py = top; py <= bottom; ++py) {
        const int64_t dy = py - cy;
        const int64_t rem = rr - dy * dy;
        if (rem < 0) continue;
        const int64_t half = static_cast<int64_t>(std::sqrt(static_cast<double>(rem)));
        const int64_t left = std::max<int64_t>(0, int64_t(cx) - half);
        const int64_t right = std::min<int64_t>(width_ - 1, int64_t(cx) + half);
        if (left <= right) std::fill(pixels_.begin() + static_cast<size_t>(py) * width_ + left,
                                     pixels_.begin() + static_cast<size_t>(py) * width_ + right + 1, rgba);
    }
    return true;
}
bool FramebufferSurface::blendPixel(uint32_t x, uint32_t y, uint32_t src) {
    if (!valid_ || x >= width_ || y >= height_) return false;
    uint32_t& dst = pixels_[static_cast<size_t>(y) * width_ + x];
    const uint32_t sa = src & 0xffu, da = dst & 0xffu;
    const uint32_t outA = sa + (da * (255u - sa) + 127u) / 255u;
    if (!outA) { dst = 0; return true; }
    uint32_t out = 0;
    for (unsigned shift : {24u, 16u, 8u}) {
        const uint32_t sc = (src >> shift) & 0xffu, dc = (dst >> shift) & 0xffu;
        const uint32_t premul = sc * sa + (dc * da * (255u - sa) + 127u) / 255u;
        out |= ((premul + outA / 2u) / outA) << shift;
    }
    dst = out | outA; return true;
}
bool FramebufferSurface::drawText(int32_t x, int32_t y, const std::string& utf8, uint32_t rgba, uint32_t scale, TextRenderStats* stats) {
    if (!valid_ || scale < 1 || scale > 8) return false;
    TextRenderStats local; int64_t cursorX=x, cursorY=y;
    for (size_t i=0; i<utf8.size();) {
        uint32_t cp=nextCodepoint(utf8,i);
        if (cp=='\n') { cursorX=x; cursorY+=int64_t(8)*scale; ++local.lines; continue; }
        if (cp=='\r') continue;
        if (cp=='\t') { cursorX+=int64_t(24)*scale; continue; }
        if (cp<0x20 || cp>0x7e) { cp='?'; ++local.unsupported; }
        const auto cols=glyph(cp);
        for (int gx=0;gx<5;++gx) for (int gy=0;gy<7;++gy) if (cols[gx]&(1u<<gy)) {
            int64_t px=cursorX+int64_t(gx)*scale, py=cursorY+int64_t(gy)*scale;
            for (uint32_t sy=0;sy<scale;++sy) for (uint32_t sx=0;sx<scale;++sx) {
                int64_t dx=px+sx,dy=py+sy;
                if (dx>=0&&dy>=0&&dx<width_&&dy<height_) setPixel(uint32_t(dx),uint32_t(dy),rgba);
            }
        }
        ++local.glyphs; cursorX+=int64_t(6)*scale;
    }
    if (stats) *stats=local;
    return true;
}

uint64_t FramebufferSurface::checksum() const {
    uint64_t hash = 1469598103934665603ull;
    for (uint32_t p : pixels_) { hash ^= p; hash *= 1099511628211ull; }
    return hash;
}
size_t FramebufferSurface::nonZeroPixels() const {
    size_t n = 0; for (uint32_t p : pixels_) if (p) ++n; return n;
}
int cmdSurfaceInspect() {
    std::printf("Chromo Display Surface, Drawing, Text & UI (M4.5)\n");
    std::printf("Surface model       : native in-memory framebuffer\n");
    std::printf("Pixel format        : RGBA8888 (uint32_t 0xRRGGBBAA)\n");
    std::printf("Operations          : pixels, shapes, alpha blend, bitmap text\n");
    std::printf("Maximum dimensions  : 16384x16384 (subject to memory cap)\n");
    std::printf("Framebuffer limit   : 64 MiB per surface\n");
    std::printf("Drawing primitives  : line, outline/fill circle, clipped rectangle\n");
    std::printf("Alpha               : source-over RGBA8888 pixel blending\n");
    std::printf("Text font           : built-in 5x7 bitmap ASCII glyphs\n");
    std::printf("Text features       : UTF-8 decode, newline, tab, scale 1..8, clipping\n");
    std::printf("UI components       : Panel, Label, Button, Row, Column\n");
    std::printf("Unsupported glyphs  : rendered as replacement '?'\n");
    std::printf("Bounds policy       : reject pixels; clip supported drawing operations\n");
    std::printf("Display output      : not connected\n");
    std::printf("Compositor/VNC       : not implemented (M5 planned)\n");
    std::printf("ArkTS integration   : not implemented\n");
    return 0;
}
int cmdSurfaceCreate(const std::string& name, const std::string& widthText, const std::string& heightText) {
    uint32_t w=0,h=0;
    if (!validName(name) || !parseDimension(widthText,w) || !parseDimension(heightText,h)) {
        std::fprintf(stderr,"Surface: expected a single-line name and dimensions in range 1..16384\n"); return 64;
    }
    FramebufferSurface s(name,w,h);
    if (!s.valid()) { std::fprintf(stderr,"Surface creation failed: %s\n",s.error().c_str()); return 64; }
    std::printf("Framebuffer surface created (M4.1)\nName       : %s\nDimensions : %ux%u\nFormat     : RGBA8888\nMemory     : %zu bytes\nInitial    : transparent black (0x00000000)\n",
                s.name().c_str(),s.width(),s.height(),s.byteSize());
    std::printf("Output     : in-memory only; no display or VNC connection\n"); return 0;
}
int cmdSurfaceDemo() {
    FramebufferSurface s("ChromoDemo",8,6);
    if (!s.valid() || !s.clear(0x000000ffu) || !s.fillRect(2,1,3,3,0xff0000ffu) || !s.setPixel(0,0,0x00ff00ffu)) return 1;
    uint32_t p=0; if (!s.getPixel(2,1,p) || p != 0xff0000ffu) return 1;
    uint32_t untouched=0; if (!s.getPixel(7,5,untouched) || untouched != 0x000000ffu) return 1;
    std::printf("Chromo drawing primitives demonstration (M4.2)\n");
    std::printf("create      -> %ux%u RGBA8888 (%zu bytes)\n",s.width(),s.height(),s.byteSize());
    std::printf("clear       -> 0x000000FF\nfillRect    -> x=2 y=1 width=3 height=3 color=0xFF0000FF\nsetPixel    -> x=0 y=0 color=0x00FF00FF\ngetPixel    -> (2,1) = 0x%08X\n",p);
    std::printf("non-zero    -> %zu pixels\nchecksum    -> 0x%016llX\n",s.nonZeroPixels(),static_cast<unsigned long long>(s.checksum()));
    std::printf("bounds test -> out-of-range pixel rejected: %s\n",s.setPixel(8,0,0xffffffffu)?"FAIL":"PASS");
    FramebufferSurface d("DrawingDemo", 16, 12);
    if (!d.valid() || !d.clear(0x000000ffu) || !d.drawLine(-4, 0, 15, 11, 0xffffffffu) ||
        !d.fillRectClipped(-2, 2, 6, 3, 0x0000ffffu) || !d.drawCircle(8, 6, 4, 0xff0000ffu) ||
        !d.fillCircle(12, 8, 2, 0x00ff00ffu) || !d.blendPixel(0, 0, 0xff000080u)) return 1;
    uint32_t blended = 0, clipped = 0, outline = 0, filled = 0, lineEnd = 0;
    if (!d.getPixel(0, 0, blended) || blended != 0x800000ffu ||
        !d.getPixel(0, 2, clipped) || clipped != 0x0000ffffu ||
        !d.getPixel(8, 2, outline) || outline != 0xff0000ffu ||
        !d.getPixel(12, 8, filled) || filled != 0x00ff00ffu ||
        !d.getPixel(15, 11, lineEnd) || lineEnd != 0xffffffffu) return 1;
    std::printf("drawing    -> clipped line, clipped rectangle, circle outline, filled circle: PASS\n");
    std::printf("pixel test -> clipped=0x%08X outline=0x%08X filled=0x%08X: PASS\n", clipped, outline, filled);
    std::printf("alpha      -> source-over blend result 0x%08X: PASS\n", blended);
    std::printf("Result      : framebuffer and drawing primitives passed\nScope       : native memory only; no display surface, compositor, ArkTS, or VNC output\n");
    return 0;
}
int cmdSurfaceTextDemo() {
    FramebufferSurface s("TextDemo", 96, 48);
    if (!s.valid() || !s.clear(0x101820ffu)) return 1;
    TextRenderStats a,b,u,t;
    if (!s.drawText(2,2,"Chromo M4.3",0xffffffffu,1,&a) ||
        !s.drawText(2,12,"Text\nEngine",0x00ff00ffu,1,&b) ||
        !s.drawText(62,2,"A",0xff0000ffu,2,nullptr) ||
        !s.drawText(2,30,"A\xe2\x98\x83" "B",0xffffffffu,1,&u) ||
        !s.drawText(2,40,"A\tB",0xffffffffu,1,&t)) return 1;
    uint32_t px=0;
    if (!s.getPixel(2,4,px) || px!=0xffffffffu || a.glyphs!=11 || b.glyphs!=10 || b.lines!=2 || u.glyphs!=3 || u.unsupported!=1 || t.glyphs!=2) return 1;
    if (!s.drawText(-3,-2,"CLIP",0xabcdefff,1,nullptr) || s.drawText(0,0,"bad",0xffffffffu,0,nullptr)) return 1;
    std::printf("Chromo bitmap text rendering demonstration (M4.3)\n");
    std::printf("font        -> built-in 5x7 bitmap glyphs\n");
    std::printf("text        -> ASCII glyphs, spacing and cursor advance: PASS\n");
    std::printf("layout      -> newline, tab support, scale 1..8: PASS\n");
    std::printf("UTF-8       -> unsupported codepoint replaced with '?': PASS (%zu)\n",u.unsupported);
    std::printf("clipping    -> partially off-surface text safely clipped: PASS\n");
    std::printf("validation  -> invalid scale rejected: PASS\n");
    std::printf("glyphs      -> %zu rendered in primary sample\n",a.glyphs);
    std::printf("checksum    -> 0x%016llX\n",static_cast<unsigned long long>(s.checksum()));
    std::printf("Result      : bitmap text rendering passed\nScope        : native framebuffer only; no font shaping, ArkTS, display output, or VNC\n");
    return 0;
}

}
