#include "magic115_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x194;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_RemedyStart), GUEST_CELL(BMagic_RemedyTintUp), GUEST_CELL(BMagic_RemedyFadeOut),
     GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
