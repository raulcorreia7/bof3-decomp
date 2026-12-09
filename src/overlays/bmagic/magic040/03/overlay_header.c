#include "magic040_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x154,
    {{GUEST_CELL(BMagic_EnlightenStart), GUEST_CELL(BMagic_EnlightenApply), GUEST_CELL(Effect_StartOnZeroTick)}}};
