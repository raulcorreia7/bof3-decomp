#include "magic132_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x1A2;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_DoomBreathStart, (Callback)BMagic_DoomBreathBrighten, (Callback)BMagic_DoomBreathFade,
     (Callback)Effect_RequestTargetOnTimerZero, (Callback)BMagic_DoomBreathEnd}
};
