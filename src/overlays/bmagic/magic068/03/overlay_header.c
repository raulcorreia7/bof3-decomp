#include "magic068_03.h"

static EMIModuleId                                   s_BMagicModuleId = 0x16C;
/* D_801EEC04 */
BMagicEffectStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_ForetellStart, (Callback)BMagic_ForetellRead, (Callback)BMagic_ForetellReadWait,
     (Callback)BMagic_ForetellShow, (Callback)BMagic_ForetellEnd}
};
