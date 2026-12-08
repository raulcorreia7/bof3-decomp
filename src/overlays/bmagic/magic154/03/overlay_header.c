#include "magic154_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x1AB, {{(Callback)BMagic_MightyChopStart, (Callback)BMagic_MightyChopThrow, (Callback)BMagic_MightyChopEnd}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)Effect_MarkDamagedOnZeroTick};
