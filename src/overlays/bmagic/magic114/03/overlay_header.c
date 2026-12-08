#include "magic114_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x193, {{(Callback)BMagic_FireWhipStart, (Callback)BMagic_FireWhipWaitTimer, (Callback)BMagic_FireWhipWaitCount}}};
Callback D_801EEC10[4] ALIGNED(4) = {(Callback)BMagic_FireWhipLaunch, (Callback)BMagic_FireWhipRaysHold,
                                     (Callback)BMagic_FireWhipCountdown, (Callback)Effect_WaitThenDamage};
u8       D_801EEC20[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
