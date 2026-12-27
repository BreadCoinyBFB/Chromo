// OpenHarmony's SetHwIcuDirectory() points ICU at OHOS's data directory. On Termux, ICU locates its
// data through the installed libicudata, so no directory override is wanted: intentionally empty.
#include "ohos/init_data.h"
void SetHwIcuDirectory() {}
