#include "magic223_03.h"

Callback g_BMagicTempestGustModeHandlers[1] = {BMagic_TempestGustStep};

Callback g_BMagicTempestGustStepHandlers[3] = {BMagic_TempestGustLaunch, BMagic_TempestGustDrift, BMagic_TempestGustSweep};

s32 D_801EFC50[4] = {512, 3584, 2560, 1536};

BattleEffect D_801EFC60[64] = {0};
