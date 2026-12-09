#include "magic010_00.h"

static EMIModuleId                                 s_BMagicModuleId = 0x14A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)Effect_StartPaletteFade, (Callback)Effect_BrightenPalette, (Callback)Effect_FadePaletteOut,
     (Callback)Effect_PlayOnce}
};
