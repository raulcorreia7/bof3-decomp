#include "magic009_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x149, {{(Callback)BMagic_ChlorineStart, (Callback)BMagic_ChlorineRelease, (Callback)Effect_CountDownTimerNextStep}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)Effect_NextStepOnZeroTick, (Callback)BMagic_ChlorineApply};
