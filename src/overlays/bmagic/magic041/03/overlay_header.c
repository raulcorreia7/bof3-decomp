#include "magic041_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x155, {{(Callback)BMagic_BerserkStart, (Callback)BMagic_BerserkTint, (Callback)BMagic_BerserkBrighten}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)Effect_NextStepOnWorkLastTick, (Callback)BMagic_BerserkFade,
                                     (Callback)Effect_MarkDamagedOnZeroTick};
