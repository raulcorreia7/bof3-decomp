#include "magic100_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x186, {{(Callback)BMagic_CycloneStart, (Callback)BMagic_CycloneWait, (Callback)Effect_MarkDamagedOnZeroTick}}};
