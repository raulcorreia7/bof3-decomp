#include "magic020_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x150;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_DisembowelStart), GUEST_FN(BMagic_DisembowelDarken), GUEST_FN(BMagic_DisembowelFlashFade),
     GUEST_FN(BMagic_DisembowelEnd), GUEST_FN(Effect_StartPlaying), GUEST_FN(Effect_PlayOnce)}
};
