#include "magic096_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x182, {{GUEST_FN(BMagic_BlizzardStart), GUEST_FN(BMagic_BlizzardHit), GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
