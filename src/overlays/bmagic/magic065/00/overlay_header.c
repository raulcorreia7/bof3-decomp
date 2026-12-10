#include "magic065_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x169;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_PilferStart, (Callback)BMagic_PilferWait, (Callback)BMagic_PilferReport,
     (Callback)BMagic_PilferEndWhenIdle}
};
