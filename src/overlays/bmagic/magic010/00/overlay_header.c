#include "magic010_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x14A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(Effect_StartPaletteFade), GUEST_FN(Effect_BrightenPalette), GUEST_FN(Effect_FadePaletteOut),
     GUEST_FN(Effect_PlayOnce)}
};
