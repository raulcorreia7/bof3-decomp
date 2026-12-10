#include "magic223_03.h"

static EMIModuleId                                  s_BMagicModuleId = 0x1BC;
/* D_801EEC04 */
MagicModuleStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_TempestStart, (Callback)Effect_RequestTargetOnTimerZero, (Callback)BMagic_TempestEnd}
};
