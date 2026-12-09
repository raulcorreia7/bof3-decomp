#include "magic146_03.h"

/* D_801EF9B4 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4)       = {GUEST_CELL(BMagic_NotingTargetUpdate)};
/* D_801EF9B8 */
GuestCallback g_BMagicNotingTargetStepHandlers[2] ALIGNED(4) = {GUEST_CELL(BMagic_NotingTargetStart),
                                                                GUEST_CELL(Effect_EndOnZeroTick)};
/* D_801EF9C0 */
GuestCallback g_BMagicNotingQuadModeHandlers[1] ALIGNED(4)   = {GUEST_CELL(BMagic_NotingQuadDraw)};
/* D_801EF9C4 */
GuestCallback g_BMagicNotingQuadStepHandlers[3] ALIGNED(4)   = {GUEST_CELL(BMagic_NotingQuadPlace),
                                                                GUEST_CELL(Effect_CountUpTimersByTwoNextStep),
                                                                GUEST_CELL(BMagic_NotingQuadEnd)};
Vec3S32       D_801EF9D0[3] ALIGNED(4)                       = {
    {0, 0,      0       },
    {0, 32768,  8388608 },
    {0, -32768, 16777216}
};
BattleEffect D_801EF9F4[64] ALIGNED(4) = {{0}};
