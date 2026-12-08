#include "magic220_03.h"

MagicModule g_BMagicModule = {0x1BA, {{(Callback)BMagic_GeoBreathStart, (Callback)Effect_RequestTargetOnTimerZero, (Callback)Effect_MarkDamagedOnZeroTick}}};
