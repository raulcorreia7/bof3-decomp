#include "magic041_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x155;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_BerserkStart), GUEST_FN(BMagic_BerserkTint), GUEST_FN(BMagic_BerserkBrighten),
     GUEST_FN(Effect_NextStepOnWorkLastTick), GUEST_FN(BMagic_BerserkFade), GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
