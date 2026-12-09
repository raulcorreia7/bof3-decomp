#include "magic078_03.h"

/* D_801F089C */
s32 g_BMagicLeechPowerRingAngles[10] = {384, 1024, 1664, 2432, 3072, 3712, 384, 384, 1024, 1664};

/* D_801F08C4 */
GuestCallback g_BMagicLeechPowerOrbStepHandlers[6] = {
    GUEST_CELL(BMagic_LeechPowerWaitOwner), GUEST_CELL(Effect_PlayCueAtTick),      GUEST_CELL(Effect_ApproachTarget),
    GUEST_CELL(Effect_PlayCueOnTimeout),    GUEST_CELL(BMagic_LeechPowerOrbMerge), GUEST_CELL(BMagic_LeechPowerOrbEnd)};
