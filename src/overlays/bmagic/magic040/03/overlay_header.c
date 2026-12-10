#include "magic040_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x154, {{(Callback)BMagic_EnlightenStart, (Callback)BMagic_EnlightenApply, (Callback)Effect_StartOnZeroTick}}};
