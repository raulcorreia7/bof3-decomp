#include "magic009_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x149;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_ChlorineStart), GUEST_FN(BMagic_ChlorineRelease), GUEST_FN(Effect_CountDownTimerNextStep),
     GUEST_FN(Effect_NextStepOnZeroTick), GUEST_FN(BMagic_ChlorineApply)}
};
