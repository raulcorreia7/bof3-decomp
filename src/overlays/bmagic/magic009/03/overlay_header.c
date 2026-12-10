#include "magic009_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x149;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_ChlorineStart, (Callback)BMagic_ChlorineRelease, (Callback)Effect_CountDownTimerNextStep,
     (Callback)Effect_NextStepOnZeroTick, (Callback)BMagic_ChlorineApply}
};
