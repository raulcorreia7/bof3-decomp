#include "magic226_03.h"

static EMIModuleId                                  s_BMagicModuleId = 0x1BE;
/* D_801EEC04 */
MagicModuleStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_MeteorStrikeInit, (Callback)Effect_RequestTargetOnTimerZero,
     (Callback)Effect_MarkDamagedOnZeroTick}
};
