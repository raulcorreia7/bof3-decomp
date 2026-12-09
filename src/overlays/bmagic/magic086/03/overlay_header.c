#include "magic086_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x17A;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_BarrierStart), GUEST_CELL(BMagic_BarrierTint), GUEST_CELL(Effect_BrightenPalette),
     GUEST_CELL(BMagic_BarrierWaitRings), GUEST_CELL(BMagic_BarrierFade), GUEST_CELL(Effect_PlayOnIdleTick)}
};
