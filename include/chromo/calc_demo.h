#pragma once
#include "chromo/ui.h"
namespace chromo {
// Source-faithful native compatibility surface for the public OpenHarmony
// Distributed Calculator sample. This is not an ArkTS/HAP bytecode executor.
UiNode makeCalcDemoCompatibilityRoot();
int cmdCalcDemoTest();
}
