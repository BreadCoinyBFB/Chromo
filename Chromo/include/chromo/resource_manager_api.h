#pragma once
#include <string>

namespace chromo {
int cmdResourceManagerInspect(const std::string& hapPath);
int cmdResourceManagerGet(const std::string& hapPath, const std::string& idText,
                          const std::string& qualifier);
}
