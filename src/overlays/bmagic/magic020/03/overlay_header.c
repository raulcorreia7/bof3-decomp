#include "magic020_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x150;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_DisembowelStart), GUEST_CELL(BMagic_DisembowelDarken), GUEST_CELL(BMagic_DisembowelFlashFade),
     GUEST_CELL(BMagic_DisembowelEnd), GUEST_CELL(Effect_StartPlaying), GUEST_CELL(Effect_PlayOnce)}
};
