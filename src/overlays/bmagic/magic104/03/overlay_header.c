#include "magic104_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x18A, {{(Callback)BMagic_SiroccoStart, (Callback)BMagic_SiroccoWaitFirstRing, (Callback)BMagic_SiroccoSecondRing}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)BMagic_SiroccoEnd};
