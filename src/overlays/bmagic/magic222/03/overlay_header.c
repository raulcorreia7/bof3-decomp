#include "magic222_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1BB,
                              {{(Callback)BMagic_CombustionInit, (Callback)Effect_CountDownTimerQueueEffect,
                                (Callback)Effect_MarkDamagedOnZeroTick}}};
