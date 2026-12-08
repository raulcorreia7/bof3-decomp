#include "magic222_03.h"

MagicModule g_BMagicModule = {0x1BB, {{(Callback)BMagic_CombustionInit, (Callback)Effect_CountDownTimerQueueEffect, (Callback)Effect_MarkDamagedOnZeroTick}}};
