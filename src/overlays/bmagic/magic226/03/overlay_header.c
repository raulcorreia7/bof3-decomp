#include "magic226_03.h"

static EMIModuleId                                  s_BMagicModuleId = 0x1BE;
/* D_801EEC04 */
MagicModuleStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_MeteorStrikeInit), GUEST_CELL(Effect_RequestTargetOnTimerZero),
     GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
