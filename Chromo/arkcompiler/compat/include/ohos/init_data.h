// Chromo replacement for OpenHarmony's <ohos/init_data.h> (an ICU extension header).
// ets_runtime/ecmascript/js_locale.h includes it unconditionally; ecma_vm.cpp calls SetHwIcuDirectory().
// See docs/bionic-adaptations.md.
#pragma once
void SetHwIcuDirectory();
