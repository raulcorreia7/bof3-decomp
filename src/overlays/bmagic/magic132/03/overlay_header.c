#include "magic132_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x1A2;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_DoomBreathStart), GUEST_CELL(BMagic_DoomBreathBrighten), GUEST_CELL(BMagic_DoomBreathFade),
     GUEST_CELL(Effect_RequestTargetOnTimerZero), GUEST_CELL(BMagic_DoomBreathEnd)}
};
