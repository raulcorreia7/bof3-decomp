#include "magic057_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x162, {{(Callback)BMagic_BoneDanceInit, (Callback)BMagic_BoneDanceTaskUpdate, (Callback)BMagic_BoneDanceEnd}}};
