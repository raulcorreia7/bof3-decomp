#include "magic117_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x196;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_RestTintSet), GUEST_CELL(Effect_BrightenPalette), GUEST_CELL(BMagic_RestDim),
     GUEST_CELL(Effect_PlayOnce)}
};
