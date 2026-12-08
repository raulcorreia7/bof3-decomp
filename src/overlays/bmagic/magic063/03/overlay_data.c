#include "magic063_03.h"

/* D_801F0400 */
Callback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {(Callback)BMagic_SuddenDeathTargetRun};
Callback D_801F0404[2] ALIGNED(4)                 = {(Callback)BMagic_SuddenDeathBurstUpdate, (Callback)BMagic_SuddenDeathOrbitUpdate};
