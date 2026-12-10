#include "magic115_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x194;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_RemedyStart, (Callback)BMagic_RemedyTintUp, (Callback)BMagic_RemedyFadeOut,
     (Callback)Effect_MarkDamagedOnZeroTick}
};
