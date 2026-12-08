#include "magic065_00.h"

MagicModule g_BMagicModule           = {0x169, {{(Callback)BMagic_PilferStart, (Callback)BMagic_PilferWait, (Callback)BMagic_PilferReport}}};
Callback    D_801EEC10[1] ALIGNED(4) = {(Callback)BMagic_PilferEndWhenIdle};
