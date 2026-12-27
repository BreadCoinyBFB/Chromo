# Android port decisions

| Upstream dependency family | Decision | Reason / acceptance evidence |
|---|---|---|
| Ark JS engine | Reuse pinned Ark runtime where compatible | Existing Chromo Ark integration is separate; verify ABI and symbols |
| Ace framework/core | Port portable sources | Must compile actual upstream files, not a stub |
| OHOS `build/ohos.gni` macros | Replace with Chromo GN templates/toolchain | OHOS build macros are not available in Android GN context |
| Rosen/render service | Replace with Chromo framebuffer/render backend | Not Android-native in this Termux target |
| Window manager previewer | Replace with Chromo surface/window adapter | Previewer is a desktop/OHOS dependency |
| hilog | Adapt to Chromo logging | Do not silently link OHOS hilog |
| Resource manager | Adapt to HAP resource resolver | Preserve HAP resource semantics |
| NAPI / platform bridge | Audit each API and implement required Android-compatible bridge | No blanket compatibility assumption |
| curl / securec / other common libs | Keep only if needed and buildable for Bionic | Verify exact source, ABI and transitive dependencies |

This is a porting decision register, not a claim that the listed replacements have already been implemented.
