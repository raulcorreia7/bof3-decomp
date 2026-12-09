#include "magic040_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x154, {{GUEST_FN(BMagic_EnlightenStart), GUEST_FN(BMagic_EnlightenApply), GUEST_FN(Effect_StartOnZeroTick)}}};
