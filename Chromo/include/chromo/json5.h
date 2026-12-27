#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>
namespace chromo {
struct JVal {
    enum T { Null, Bool, Num, Str, Arr, Obj } t = Null;
    bool b = false; double n = 0; std::string s;
    std::vector<JVal> a; std::vector<std::pair<std::string, JVal>> o;
    const JVal* get(const std::string& k) const {
        for (auto& p : o) if (p.first == k) return &p.second;
        return nullptr;
    }
    std::string str(const std::string& d = "") const { return t == Str ? s : d; }
};
// Minimal JSON5 subset: comments, trailing commas, unquoted keys, single quotes.
bool parseJson5(const std::string& text, JVal& out, std::string& err);
}
