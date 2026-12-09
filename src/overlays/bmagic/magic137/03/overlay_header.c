#include "magic137_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A3,
    {{GUEST_CELL(BMagic_CoronaStart), GUEST_CELL(Effect_CountDownTimerCallSelector), GUEST_CELL(BMagic_CoronaEnd)}}};
/* D_801EEC10 */
const BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_CoronaEnemyStart), GUEST_CELL(Effect_AddActor), GUEST_CELL(Effect_End)}
};
