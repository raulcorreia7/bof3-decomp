#include "magic057_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x162, {{GUEST_FN(BMagic_BoneDanceInit), GUEST_FN(BMagic_BoneDanceTaskUpdate), GUEST_FN(BMagic_BoneDanceEnd)}}};
