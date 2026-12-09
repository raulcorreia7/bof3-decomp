#include "magic057_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x162,
    {{GUEST_CELL(BMagic_BoneDanceInit), GUEST_CELL(BMagic_BoneDanceTaskUpdate), GUEST_CELL(BMagic_BoneDanceEnd)}}};
