#include "magic223_03.h"

static EMIModuleId                                  s_BMagicModuleId = 0x1BC;
/* D_801EEC04 */
MagicModuleStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_TempestStart), GUEST_CELL(Effect_RequestTargetOnTimerZero), GUEST_CELL(BMagic_TempestEnd)}
};
