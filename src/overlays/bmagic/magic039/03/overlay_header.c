#include "magic039_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x153,
    {{GUEST_FN(BMagic_FocusStart), GUEST_FN(Effect_NextStepOnZeroTick), GUEST_FN(Effect_MarkDamagedOnZeroTick)}}};
