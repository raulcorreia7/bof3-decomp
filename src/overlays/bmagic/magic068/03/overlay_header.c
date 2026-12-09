#include "magic068_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x16C;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_ForetellStart), GUEST_FN(BMagic_ForetellRead), GUEST_FN(BMagic_ForetellReadWait),
     GUEST_FN(BMagic_ForetellShow), GUEST_FN(BMagic_ForetellEnd)}
};
