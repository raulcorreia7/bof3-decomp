#include "magic154_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x1AB;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_MightyChopStart), GUEST_FN(BMagic_MightyChopThrow), GUEST_FN(BMagic_MightyChopEnd),
     GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
