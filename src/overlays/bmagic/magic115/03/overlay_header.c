#include "magic115_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x194;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_RemedyStart), GUEST_FN(BMagic_RemedyTintUp), GUEST_FN(BMagic_RemedyFadeOut),
     GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
