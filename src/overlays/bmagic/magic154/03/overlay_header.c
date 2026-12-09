#include "magic154_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x1AB;
/* D_801EEC04 */
BMagicRingStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_MightyChopStart), GUEST_CELL(BMagic_MightyChopThrow), GUEST_CELL(BMagic_MightyChopEnd),
     GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
