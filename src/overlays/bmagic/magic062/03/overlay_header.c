#include "magic062_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x166, {{(Callback)BMagic_CelerityStart, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)Effect_NextStep, (Callback)BMagic_CelerityApply,
                                     (Callback)BMagic_CelerityEnd};
