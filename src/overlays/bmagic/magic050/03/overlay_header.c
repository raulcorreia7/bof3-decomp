#include "magic050_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x15C, {{(Callback)BMagic_PollenStart, (Callback)BMagic_PollenSounds, (Callback)Effect_MarkDamagedOnZeroTick}}};
