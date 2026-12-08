#include "magic130_03.h"

MagicModule g_BMagicModule = {0x1A0, {{(Callback)BMagic_VenomStart, (Callback)Effect_RequestTargetOnTimerZero, (Callback)Effect_MarkDamagedOnZeroTick}}};
