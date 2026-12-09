#include "magic105_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x18B;
/* D_801EEC04 */
BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_KyrieOrbPlace), GUEST_FN(BMagic_KyrieOrbEmit), GUEST_FN(BMagic_KyrieOrbHold),
     GUEST_FN(Effect_TickOnZeroTick)}
};
