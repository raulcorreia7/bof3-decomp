#include "magic096_03.h"

MagicModule g_BMagicModule = {0x182, {{(Callback)BMagic_BlizzardStart, (Callback)BMagic_BlizzardHit, (Callback)Effect_MarkDamagedOnZeroTick}}};
