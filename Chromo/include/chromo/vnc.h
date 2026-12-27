#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace chromo {
struct VncPixelFormat {
    uint8_t bitsPerPixel=32, depth=24, bigEndian=0, trueColor=1;
    uint16_t redMax=255, greenMax=255, blueMax=255;
    uint8_t redShift=16, greenShift=8, blueShift=0;
};
std::vector<uint8_t> vncServerInit(uint16_t width, uint16_t height, const std::string& name);
std::vector<uint8_t> vncRawFramebufferUpdate(uint16_t width, uint16_t height, const std::vector<uint32_t>& rgbaPixels);
int cmdVncInspect();
int cmdVncDemo();
int cmdVncServe(const std::string& port);
int cmdVncServeHap(const std::string& hapPath, const std::string& port);
}
