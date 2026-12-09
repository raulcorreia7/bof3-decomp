#include "magic105_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x18B;
/* D_801EEC04 */
BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_KyrieOrbPlace), GUEST_CELL(BMagic_KyrieOrbEmit), GUEST_CELL(BMagic_KyrieOrbHold),
     GUEST_CELL(Effect_TickOnZeroTick)}
};
