#include "magic111_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x191, {{(Callback)BMagic_PrismStart, (Callback)BMagic_PrismEnd, (Callback)Effect_StartPlaying}}};
