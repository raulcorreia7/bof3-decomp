#include "magic048_03.h"

MagicModule g_BMagicModule = {0x15B, {{(Callback)BMagic_DreamBreathStart, (Callback)Effect_CountDownTimerQueueEffect, (Callback)Effect_MarkDamagedOnZeroTick}}};
