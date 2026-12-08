#include "magic223_03.h"

/* D_801EFC40 */
Callback g_BMagicTempestGustModeHandlers[1] = {BMagic_TempestGustStep};

/* D_801EFC44 */
Callback g_BMagicTempestGustStepHandlers[3] = {BMagic_TempestGustLaunch, BMagic_TempestGustDrift,
                                               BMagic_TempestGustSweep};

/* D_801EFC50 */
s32 g_BMagicTempestFacingAngles[4] = {512, 3584, 2560, 1536};

/* D_801EFC60 */
BattleEffect g_BMagicTempestEffects[64] = {0};
