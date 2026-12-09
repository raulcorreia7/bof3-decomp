#include "magic100_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x186, {{GUEST_FN(BMagic_CycloneStart), GUEST_FN(BMagic_CycloneWait), GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
