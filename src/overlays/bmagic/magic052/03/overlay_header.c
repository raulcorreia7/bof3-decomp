#include "magic052_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x15D,
                              {{GUEST_FN(BMagic_OvumStart), GUEST_FN(BMagic_OvumSpawn), GUEST_FN(BMagic_OvumEnd)}}};
