#include "magic154_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x1AB;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_MightyChopStart, (Callback)BMagic_MightyChopThrow, (Callback)BMagic_MightyChopEnd,
     (Callback)Effect_MarkDamagedOnZeroTick}
};
