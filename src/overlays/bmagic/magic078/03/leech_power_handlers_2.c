#include "magic078_03.h"

s32 D_801F089C[10] = {384, 1024, 1664, 2432, 3072, 3712, 384, 384, 1024, 1664};

Callback D_801F08C4[6] = {BMagic_LeechPowerWaitOwner, Effect_PlayCueAtTick, func_801F014C, Effect_PlayCueOnTimeout, BMagic_LeechPowerOrbMerge, BMagic_LeechPowerOrbEnd};
