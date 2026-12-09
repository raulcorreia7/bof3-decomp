#include "magic010_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x14A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(Effect_StartPaletteFade), GUEST_CELL(Effect_BrightenPalette), GUEST_CELL(Effect_FadePaletteOut),
     GUEST_CELL(Effect_PlayOnce)}
};
