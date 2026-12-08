#include "magic068_03.h"

MagicModule g_BMagicModule           = {0x16C, {{(Callback)BMagic_ForetellStart, (Callback)BMagic_ForetellRead, (Callback)BMagic_ForetellReadWait}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)BMagic_ForetellShow, (Callback)BMagic_ForetellEnd};
