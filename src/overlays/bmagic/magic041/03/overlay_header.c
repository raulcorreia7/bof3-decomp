#include "magic041_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x155;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_BerserkStart, (Callback)BMagic_BerserkTint, (Callback)BMagic_BerserkBrighten,
     (Callback)Effect_NextStepOnWorkLastTick, (Callback)BMagic_BerserkFade, (Callback)Effect_MarkDamagedOnZeroTick}
};
