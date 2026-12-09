#include "magic009_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x149;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_ChlorineStart), GUEST_CELL(BMagic_ChlorineRelease), GUEST_CELL(Effect_CountDownTimerNextStep),
     GUEST_CELL(Effect_NextStepOnZeroTick), GUEST_CELL(BMagic_ChlorineApply)}
};
