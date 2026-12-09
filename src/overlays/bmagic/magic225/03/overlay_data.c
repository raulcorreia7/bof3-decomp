#include "magic225_03.h"

/* D_801F0388 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4)   = {GUEST_CELL(BMagic_TemptationFlashUpdate)};
/* D_801F038C */
RGBU8         g_BMagicTemptationGlowColors[4] ALIGNED(4) = {
    {6, 2, 0},
    {6, 6, 0},
    {0, 4, 0},
    {0, 6, 0}
};
/* D_801F0398 */
GuestCallback g_BMagicTemptationFlashStepHandlers[5] ALIGNED(4) = {
    GUEST_CELL(BMagic_TemptationFlashStart), GUEST_CELL(BMagic_TemptationFlashRise), GUEST_CELL(Effect_CountUpAndStep),
    GUEST_CELL(BMagic_TemptationFlashWait), GUEST_CELL(BMagic_TemptationFlashEnd)};
/* D_801F03AC */
GuestCallback g_BMagicTemptationActorStepHandlers[4] ALIGNED(4) = {
    GUEST_CELL(BMagic_TemptationActorUpdate), GUEST_CELL(BMagic_TemptationActorPlace),
    GUEST_CELL(BMagic_TemptationActorFly), GUEST_CELL(BMagic_TemptationActorEnd)};
/* D_801F03BC */
BattleEffect g_BMagicTemptationActors[32] ALIGNED(4) = {{0}};
