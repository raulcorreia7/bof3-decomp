#include "magic226_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1BE,
                              {{(Callback)BMagic_MeteorStrikeInit, (Callback)Effect_RequestTargetOnTimerZero,
                                (Callback)Effect_MarkDamagedOnZeroTick}}};
