#include "magic105_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x18B, {{(Callback)BMagic_KyrieOrbPlace, (Callback)BMagic_KyrieOrbEmit, (Callback)BMagic_KyrieOrbHold}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)Effect_TickOnZeroTick};
