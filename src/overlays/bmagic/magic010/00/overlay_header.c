#include "magic010_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x14A, {{(Callback)Effect_StartPaletteFade, (Callback)Effect_BrightenPalette, (Callback)Effect_FadePaletteOut}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)Effect_PlayOnce};
