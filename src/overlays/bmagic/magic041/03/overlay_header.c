#include "magic041_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x155;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_BerserkStart), GUEST_CELL(BMagic_BerserkTint), GUEST_CELL(BMagic_BerserkBrighten),
     GUEST_CELL(Effect_NextStepOnWorkLastTick), GUEST_CELL(BMagic_BerserkFade),
     GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
