#include "magic096_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x182,
    {{GUEST_CELL(BMagic_BlizzardStart), GUEST_CELL(BMagic_BlizzardHit), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}}};
