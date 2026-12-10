#include "magic020_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x150;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_DisembowelStart, (Callback)BMagic_DisembowelDarken, (Callback)BMagic_DisembowelFlashFade,
     (Callback)BMagic_DisembowelEnd, (Callback)Effect_StartPlaying, (Callback)Effect_PlayOnce}
};
