#pragma once
#include <cstdio>
#define CHROMO_ERR(...) do { std::fprintf(stderr, "chromo: error: "); std::fprintf(stderr, __VA_ARGS__); std::fputc('\n', stderr);} while (0)
