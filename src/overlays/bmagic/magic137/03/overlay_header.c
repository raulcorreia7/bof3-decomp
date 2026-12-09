#include "magic137_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x1A3, {{GUEST_FN(BMagic_CoronaStart), GUEST_FN(Effect_CountDownTimerCallSelector), GUEST_FN(BMagic_CoronaEnd)}}};
/* D_801EEC10 */
const BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_CoronaEnemyStart), GUEST_FN(Effect_AddActor), GUEST_FN(Effect_End)}
};
