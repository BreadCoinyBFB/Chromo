#pragma once
#include <cstdint>
#include <string>

namespace chromo {
int cmdHiLogInspect();
int cmdHiLogDemo();
int cmdHiLogWrite(const std::string& level, const std::string& domainText,
                  const std::string& tag, const std::string& message);
}
