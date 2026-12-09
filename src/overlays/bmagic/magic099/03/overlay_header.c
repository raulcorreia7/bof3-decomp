#include "magic099_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x185;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_MyollnirStart), GUEST_CELL(BMagic_MyollnirFadeOut), GUEST_CELL(BMagic_MyollnirWaitChildren),
     GUEST_CELL(Effect_BrightenPalette), GUEST_CELL(BMagic_MyollnirEnd)}
};
