#include "magic114_03.h"

static EMIModuleId s_BMagicModuleId                           = 0x193;
/* D_801EEC04 */
Callback           g_BMagicFireWhipModeHandlers[7] ALIGNED(4) = {
    (Callback)BMagic_FireWhipStart,  (Callback)BMagic_FireWhipWaitTimer, (Callback)BMagic_FireWhipWaitCount,
    (Callback)BMagic_FireWhipLaunch, (Callback)BMagic_FireWhipRaysHold,  (Callback)BMagic_FireWhipCountdown,
    (Callback)Effect_WaitThenDamage};
u8 D_801EEC20[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
