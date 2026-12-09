#include "magic223_03.h"

/* D_801EFC40 */
GuestCallback g_BMagicTempestGustModeHandlers[1] = {GUEST_CELL(BMagic_TempestGustStep)};

/* D_801EFC44 */
GuestCallback g_BMagicTempestGustStepHandlers[3] = {
    GUEST_CELL(BMagic_TempestGustLaunch), GUEST_CELL(BMagic_TempestGustDrift), GUEST_CELL(BMagic_TempestGustSweep)};

/* D_801EFC50 */
s32 g_BMagicTempestFacingAngles[4] = {512, 3584, 2560, 1536};

/* D_801EFC60 */
BattleEffect g_BMagicTempestEffects[64] = {0};
