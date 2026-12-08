#include "magic039_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x153,
    {{(Callback)BMagic_FocusStart, (Callback)Effect_NextStepOnZeroTick, (Callback)Effect_MarkDamagedOnZeroTick}}};
