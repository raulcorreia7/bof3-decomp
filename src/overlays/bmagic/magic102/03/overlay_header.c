#include "magic102_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x188, {{(Callback)BMagic_QuakeStart, (Callback)BMagic_QuakeRumble, (Callback)BMagic_QuakeHeave}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)BMagic_QuakeEnd};
