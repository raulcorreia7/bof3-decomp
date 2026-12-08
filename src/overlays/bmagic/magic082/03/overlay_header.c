#include "magic082_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x178, {{(Callback)BMagic_SteroidsStart, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)Effect_NextStep, (Callback)BMagic_SteroidsFade,
                                     (Callback)Effect_StartOnZeroTick};
