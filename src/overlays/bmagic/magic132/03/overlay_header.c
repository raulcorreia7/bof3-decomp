#include "magic132_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x1A2, {{(Callback)BMagic_DoomBreathStart, (Callback)BMagic_DoomBreathBrighten, (Callback)BMagic_DoomBreathFade}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)Effect_RequestTargetOnTimerZero, (Callback)BMagic_DoomBreathEnd};
