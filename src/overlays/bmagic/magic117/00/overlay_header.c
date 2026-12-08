#include "magic117_00.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x196, {{(Callback)BMagic_RestTintSet, (Callback)Effect_BrightenPalette, (Callback)BMagic_RestDim}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)Effect_PlayOnce};
