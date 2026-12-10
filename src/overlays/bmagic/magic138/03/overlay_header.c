#include "magic138_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A4, {{(Callback)BMagic_MainCannonStart, (Callback)BMagic_MainCannonFire, (Callback)BMagic_MainCannonEnd}}};
