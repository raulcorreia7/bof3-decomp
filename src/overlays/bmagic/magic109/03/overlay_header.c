#include "magic109_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x18F,
                              {{(Callback)BMagic_SwirlStart, (Callback)BMagic_SwirlGrow, (Callback)BMagic_SwirlHold}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)BMagic_SwirlShrink};
