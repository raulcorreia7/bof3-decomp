#include "magic150_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A9, {{(Callback)BMagic_EyeBeamStart, (Callback)BMagic_EyeBeamCharge, (Callback)BMagic_EyeBeamWaitSparks}}};
Callback D_801EEC10[4] ALIGNED(4) = {(Callback)BMagic_EyeBeamWiden, (Callback)BMagic_EyeBeamFire,
                                     (Callback)BMagic_EyeBeamShrink, (Callback)Effect_StartPlaying};
