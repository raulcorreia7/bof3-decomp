#include "magic110_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x190;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_RagnarokStart, (Callback)BMagic_RagnarokWaitChildren, (Callback)BMagic_RagnarokFadeIn,
     (Callback)BMagic_RagnarokBurst, (Callback)BMagic_RagnarokFadeOut, (Callback)Effect_StartPlaying}
};
