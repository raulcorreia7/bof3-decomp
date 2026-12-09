#include "magic046_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x15A,
    {{GUEST_CELL(BMagic_FirebreathPlace), GUEST_CELL(BMagic_FirebreathSpawnMotes), GUEST_CELL(Effect_TickOnZeroTick)}}};
/* D_801EEC10 */
const BMagicBreathStepHandlers g_BMagicEffectStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_FirebreathEnemyStart), GUEST_CELL(Effect_AddActor), GUEST_CELL(Effect_End)}
};
