#include "magic100_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x186,
    {{GUEST_CELL(BMagic_CycloneStart), GUEST_CELL(BMagic_CycloneWait), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
