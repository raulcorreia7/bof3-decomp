#include "magic099_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule           = {0x185, {{(Callback)BMagic_MyollnirStart, (Callback)BMagic_MyollnirFadeOut, (Callback)BMagic_MyollnirWaitChildren}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)Effect_BrightenPalette, (Callback)BMagic_MyollnirEnd};
