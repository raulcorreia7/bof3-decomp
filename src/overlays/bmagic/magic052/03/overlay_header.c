#include "magic052_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x15D,
                              {{(Callback)BMagic_OvumStart, (Callback)BMagic_OvumSpawn, (Callback)BMagic_OvumEnd}}};
