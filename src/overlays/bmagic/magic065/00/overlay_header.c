#include "magic065_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x169;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_PilferStart), GUEST_FN(BMagic_PilferWait), GUEST_FN(BMagic_PilferReport),
     GUEST_FN(BMagic_PilferEndWhenIdle)}
};
