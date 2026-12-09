#include "magic105_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x18B;
/* D_801EEC04 */
BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_KyrieOrbPlace, (Callback)BMagic_KyrieOrbEmit, (Callback)BMagic_KyrieOrbHold,
     (Callback)Effect_TickOnZeroTick}
};
