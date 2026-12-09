#include "magic110_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x190;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_RagnarokStart), GUEST_FN(BMagic_RagnarokWaitChildren), GUEST_FN(BMagic_RagnarokFadeIn),
     GUEST_FN(BMagic_RagnarokBurst), GUEST_FN(BMagic_RagnarokFadeOut), GUEST_FN(Effect_StartPlaying)}
};
