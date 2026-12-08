#include "magic086_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x17A, {{(Callback)BMagic_BarrierStart, (Callback)BMagic_BarrierTint, (Callback)Effect_BrightenPalette}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)BMagic_BarrierWaitRings, (Callback)BMagic_BarrierFade,
                                     (Callback)Effect_PlayOnIdleTick};
