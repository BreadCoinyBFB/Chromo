// libc++ >= 19 removed the generic std::char_traits<T> template; ets_runtime uses
// std::basic_string_view<unsigned char>. Explicit specialization restoring the old semantics.
// Force-included ONLY into the sources that need it (see arkcompiler/CMakeLists.txt) so that
// ccache/ninja do not invalidate the rest of the build. See docs/bionic-adaptations.md.
#pragma once
#include <cstddef>
#include <cstring>
#include <cwchar>
#include <ios>
#include <string>
namespace std {
template <>
struct char_traits<unsigned char> {
    using char_type = unsigned char;
    using int_type = unsigned int;
    using off_type = streamoff;
    using pos_type = streampos;
    using state_type = mbstate_t;
    static constexpr void assign(char_type &r, const char_type &a) noexcept { r = a; }
    static constexpr bool eq(char_type a, char_type b) noexcept { return a == b; }
    static constexpr bool lt(char_type a, char_type b) noexcept { return a < b; }
    static constexpr int compare(const char_type *s1, const char_type *s2, size_t n)
    {
        for (; n != 0; --n, ++s1, ++s2) {
            if (lt(*s1, *s2)) { return -1; }
            if (lt(*s2, *s1)) { return 1; }
        }
        return 0;
    }
    static constexpr size_t length(const char_type *s)
    {
        size_t len = 0;
        for (; !eq(*s, char_type(0)); ++s) { ++len; }
        return len;
    }
    static constexpr const char_type *find(const char_type *s, size_t n, const char_type &a)
    {
        for (; n != 0; --n, ++s) {
            if (eq(*s, a)) { return s; }
        }
        return nullptr;
    }
    static char_type *move(char_type *d, const char_type *s, size_t n)
    {
        return n == 0 ? d : static_cast<char_type *>(memmove(d, s, n));
    }
    static char_type *copy(char_type *d, const char_type *s, size_t n)
    {
        return n == 0 ? d : static_cast<char_type *>(memcpy(d, s, n));
    }
    static char_type *assign(char_type *d, size_t n, char_type a)
    {
        return n == 0 ? d : static_cast<char_type *>(memset(d, a, n));
    }
    static constexpr char_type to_char_type(int_type c) noexcept { return static_cast<char_type>(c); }
    static constexpr int_type to_int_type(char_type c) noexcept { return static_cast<int_type>(c); }
    static constexpr bool eq_int_type(int_type a, int_type b) noexcept { return a == b; }
    static constexpr int_type eof() noexcept { return static_cast<int_type>(-1); }
    static constexpr int_type not_eof(int_type c) noexcept { return eq_int_type(c, eof()) ? ~eof() : c; }
};
}  // namespace std
