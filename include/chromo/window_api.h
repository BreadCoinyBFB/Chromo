#pragma once
#include <string>
namespace chromo {
int cmdWindowInspect();
int cmdWindowDemo();
int cmdWindowCreate(const std::string& name, const std::string& widthText, const std::string& heightText);
}
