#include "magic132_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x1A2;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_DoomBreathStart), GUEST_FN(BMagic_DoomBreathBrighten), GUEST_FN(BMagic_DoomBreathFade),
     GUEST_FN(Effect_RequestTargetOnTimerZero), GUEST_FN(BMagic_DoomBreathEnd)}
};
