#include "magic065_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x169;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_PilferStart), GUEST_CELL(BMagic_PilferWait), GUEST_CELL(BMagic_PilferReport),
     GUEST_CELL(BMagic_PilferEndWhenIdle)}
};
