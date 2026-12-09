#include "magic086_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x17A;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_BarrierStart), GUEST_FN(BMagic_BarrierTint), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(BMagic_BarrierWaitRings), GUEST_FN(BMagic_BarrierFade), GUEST_FN(Effect_PlayOnIdleTick)}
};
