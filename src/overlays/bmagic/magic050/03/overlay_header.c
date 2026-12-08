#include "magic050_03.h"

MagicModule g_BMagicModule = {0x15C, {{(Callback)BMagic_PollenStart, (Callback)BMagic_PollenSounds, (Callback)Effect_MarkDamagedOnZeroTick}}};
