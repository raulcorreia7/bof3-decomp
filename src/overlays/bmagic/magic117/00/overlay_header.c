#include "magic117_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x196;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_RestTintSet), GUEST_FN(Effect_BrightenPalette), GUEST_FN(BMagic_RestDim),
     GUEST_FN(Effect_PlayOnce)}
};
