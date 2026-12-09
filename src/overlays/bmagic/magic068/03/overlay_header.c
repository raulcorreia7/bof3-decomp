#include "magic068_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x16C;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_ForetellStart), GUEST_CELL(BMagic_ForetellRead), GUEST_CELL(BMagic_ForetellReadWait),
     GUEST_CELL(BMagic_ForetellShow), GUEST_CELL(BMagic_ForetellEnd)}
};
