#include "magic145_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A7, {{(Callback)BMagic_NotingStart, (Callback)Effect_NextStepOnZeroTick, (Callback)Effect_PlayOnce}}};
