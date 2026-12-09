#include "magic110_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x190;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_RagnarokStart), GUEST_CELL(BMagic_RagnarokWaitChildren), GUEST_CELL(BMagic_RagnarokFadeIn),
     GUEST_CELL(BMagic_RagnarokBurst), GUEST_CELL(BMagic_RagnarokFadeOut), GUEST_CELL(Effect_StartPlaying)}
};
