#include "magic115_03.h"

MagicModule g_BMagicModule           = {0x194, {{(Callback)BMagic_RemedyStart, (Callback)BMagic_RemedyTintUp, (Callback)BMagic_RemedyFadeOut}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)Effect_MarkDamagedOnZeroTick};
