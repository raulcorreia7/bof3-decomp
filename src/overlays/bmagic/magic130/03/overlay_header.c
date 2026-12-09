#include "magic130_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A0,
    {{GUEST_FN(BMagic_VenomStart), GUEST_FN(Effect_RequestTargetOnTimerZero), GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
