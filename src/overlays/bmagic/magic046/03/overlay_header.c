#include "magic046_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x15A,
    {{GUEST_FN(BMagic_FirebreathPlace), GUEST_FN(BMagic_FirebreathSpawnMotes), GUEST_FN(Effect_TickOnZeroTick)}}};
/* D_801EEC10 */
const BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_FirebreathEnemyStart), GUEST_FN(Effect_AddActor), GUEST_FN(Effect_End)}
};
