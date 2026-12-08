#include "magic161_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1AE, {{(Callback)BMagic_TimedBlowStart, (Callback)BMagic_TimedBlowWait, (Callback)Effect_StartPlaying}}};
