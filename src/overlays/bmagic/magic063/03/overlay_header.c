#include "magic063_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x167,
                              {{(Callback)BMagic_SuddenDeathTargetStart, (Callback)BMagic_SuddenDeathTargetWait,
                                (Callback)BMagic_SuddenDeathTargetEnd}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)BMagic_SuddenDeathBurstSpawn, (Callback)Effect_EndOnZeroTick};
