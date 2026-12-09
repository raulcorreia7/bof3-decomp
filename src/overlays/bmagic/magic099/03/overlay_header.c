#include "magic099_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x185;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_MyollnirStart), GUEST_FN(BMagic_MyollnirFadeOut), GUEST_FN(BMagic_MyollnirWaitChildren),
     GUEST_FN(Effect_BrightenPalette), GUEST_FN(BMagic_MyollnirEnd)}
};
