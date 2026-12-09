#include "magic151_03.h"

/* D_801F24F0 */
GuestCallback g_BMagicAccessionRayStepHandlers[3] = {
    GUEST_CELL(BMagic_AccessionRayStart), GUEST_CELL(BMagic_AccessionRayGrow), GUEST_CELL(BMagic_AccessionRayFade)};

/* D_801F24FC */
GuestCallback g_BMagicAccessionBandStepHandlers[4] = {GUEST_CELL(BMagic_AccessionBandStart),
                                                      GUEST_CELL(BMagic_AccessionBandGrow), GUEST_CELL(Effect_Wait),
                                                      GUEST_CELL(Effect_CountDownByTwoAndEnd)};

/* D_801F250C */
GuestCallback g_BMagicAccessionGlowStepHandlers[3] = {
    GUEST_CELL(BMagic_AccessionGlowStart), GUEST_CELL(BMagic_AccessionGlowGrow), GUEST_CELL(Effect_RiseUntilTimerZero)};
