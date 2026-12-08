#include "magic167_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1B1, {{(Callback)BMagic_LastResortStart, (Callback)Effect_PreparePalette, (Callback)Effect_BrightenPalette}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)Effect_Pause, (Callback)BMagic_LastResortFadeDown,
                                     (Callback)Effect_MarkDamagedOnZeroTick};
