#include "magic099_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x185;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_MyollnirStart, (Callback)BMagic_MyollnirFadeOut, (Callback)BMagic_MyollnirWaitChildren,
     (Callback)Effect_BrightenPalette, (Callback)BMagic_MyollnirEnd}
};
