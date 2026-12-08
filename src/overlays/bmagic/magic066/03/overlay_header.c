#include "magic066_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x16A, {{(Callback)BMagic_TsunamiStart, (Callback)BMagic_TsunamiRings, (Callback)Effect_PlayOnIdleTick}}};
