#include "magic220_03.h"

static EMIModuleId                                  s_BMagicModuleId = 0x1BA;
/* D_801EEC04 */
MagicModuleStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_GeoBreathStart), GUEST_FN(Effect_RequestTargetOnTimerZero),
     GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
