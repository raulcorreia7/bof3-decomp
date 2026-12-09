#include "magic117_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x196;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_RestTintSet, (Callback)Effect_BrightenPalette, (Callback)BMagic_RestDim,
     (Callback)Effect_PlayOnce}
};
