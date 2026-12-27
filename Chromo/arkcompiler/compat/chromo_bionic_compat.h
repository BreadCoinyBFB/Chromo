// Force-included (-include) into every Ark C++ translation unit built by Chromo.
// Bionic adaptations; see docs/bionic-adaptations.md. Does not modify OpenHarmony sources.
#pragma once
#include <stdlib.h>
#if defined(__ANDROID__) && defined(__ANDROID_API__) && __ANDROID_API__ < 28
// aligned_alloc exists in libc on Android >= 9 (API 28) but is only declared when the
// compile-time API level is >= 28. Termux's default level is lower. The target device
// (Android 16) provides the symbol at runtime.
#ifdef __cplusplus
extern "C" {
#endif
void* aligned_alloc(size_t alignment, size_t size);
#ifdef __cplusplus
}
#endif
#endif
