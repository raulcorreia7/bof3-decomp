#include "magic110_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x190, {{(Callback)BMagic_RagnarokStart, (Callback)BMagic_RagnarokWaitChildren, (Callback)BMagic_RagnarokFadeIn}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)BMagic_RagnarokBurst, (Callback)BMagic_RagnarokFadeOut,
                                     (Callback)Effect_StartPlaying};
