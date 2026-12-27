#include "chromo/json5.h"
#include <cctype>
#include <cstdlib>
namespace chromo {
namespace {
struct P {
    const std::string& s; size_t i = 0; std::string err;
    explicit P(const std::string& t) : s(t) {}
    void ws() {
        for (;;) {
            while (i < s.size() && isspace((unsigned char)s[i])) ++i;
            if (s.compare(i, 2, "//") == 0) { while (i < s.size() && s[i] != '\n') ++i; }
            else if (s.compare(i, 2, "/*") == 0) { size_t e = s.find("*/", i + 2); i = e == std::string::npos ? s.size() : e + 2; }
            else break;
        }
    }
    bool fail(const char* m) { if (err.empty()) err = std::string(m) + " at offset " + std::to_string(i); return false; }
    bool str(std::string& o) {
        char q = s[i++]; o.clear();
        while (i < s.size() && s[i] != q) {
            if (s[i] == '\\' && i + 1 < s.size()) {
                ++i; char c = s[i];
                o += c == 'n' ? '\n' : c == 't' ? '\t' : c;
            } else o += s[i];
            ++i;
        }
        if (i >= s.size()) return fail("unterminated string");
        ++i; return true;
    }
    bool val(JVal& v) {
        ws(); if (i >= s.size()) return fail("unexpected end");
        char c = s[i];
        if (c == '{') {
            ++i; v.t = JVal::Obj;
            for (;;) {
                ws(); if (i < s.size() && s[i] == '}') { ++i; return true; }
                std::string k;
                if (i < s.size() && (s[i] == '"' || s[i] == '\'')) { if (!str(k)) return false; }
                else { while (i < s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_' || s[i] == '$')) k += s[i++]; if (k.empty()) return fail("bad key"); }
                ws(); if (i >= s.size() || s[i] != ':') return fail("expected ':'"); ++i;
                JVal x; if (!val(x)) return false;
                v.o.emplace_back(k, std::move(x));
                ws(); if (i < s.size() && s[i] == ',') ++i;
            }
        }
        if (c == '[') {
            ++i; v.t = JVal::Arr;
            for (;;) {
                ws(); if (i < s.size() && s[i] == ']') { ++i; return true; }
                JVal x; if (!val(x)) return false;
                v.a.push_back(std::move(x));
                ws(); if (i < s.size() && s[i] == ',') ++i;
            }
        }
        if (c == '"' || c == '\'') { v.t = JVal::Str; return str(v.s); }
        if (s.compare(i, 4, "true") == 0) { v.t = JVal::Bool; v.b = true; i += 4; return true; }
        if (s.compare(i, 5, "false") == 0) { v.t = JVal::Bool; i += 5; return true; }
        if (s.compare(i, 4, "null") == 0) { i += 4; return true; }
        char* end; v.n = strtod(s.c_str() + i, &end);
        if (end == s.c_str() + i) return fail("unexpected token");
        v.t = JVal::Num; i = end - s.c_str(); return true;
    }
};
}
bool parseJson5(const std::string& text, JVal& out, std::string& err) {
    P p(text); if (!p.val(out)) { err = p.err; return false; }
    return true;
}
}
