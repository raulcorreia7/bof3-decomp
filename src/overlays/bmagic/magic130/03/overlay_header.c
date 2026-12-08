#include "magic130_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A0,
    {{(Callback)BMagic_VenomStart, (Callback)Effect_RequestTargetOnTimerZero, (Callback)Effect_MarkDamagedOnZeroTick}}};
