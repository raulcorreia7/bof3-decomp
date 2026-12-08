#include "magic116_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x195,
                                        {{(Callback)BMagic_UtmostAttackStart, (Callback)BMagic_UtmostAttackWaitCaster,
                                          (Callback)BMagic_UtmostAttackStream}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)BMagic_UtmostAttackEnd};
