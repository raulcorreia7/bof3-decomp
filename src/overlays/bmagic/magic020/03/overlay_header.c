#include "magic020_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x150,
    {{(Callback)BMagic_DisembowelStart, (Callback)BMagic_DisembowelDarken, (Callback)BMagic_DisembowelFlashFade}}};
Callback D_801EEC10[3] ALIGNED(4) = {(Callback)BMagic_DisembowelEnd, (Callback)Effect_StartPlaying,
                                     (Callback)Effect_PlayOnce};
