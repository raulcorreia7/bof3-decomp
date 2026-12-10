#include "magic086_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x17A;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_BarrierStart, (Callback)BMagic_BarrierTint, (Callback)Effect_BrightenPalette,
     (Callback)BMagic_BarrierWaitRings, (Callback)BMagic_BarrierFade, (Callback)Effect_PlayOnIdleTick}
};
