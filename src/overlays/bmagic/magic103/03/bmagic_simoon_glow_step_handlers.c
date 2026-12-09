#include "magic103_03.h"

/* D_801F07C4 */
GuestCallback g_BMagicSimoonGlowStepHandlers[4] = {GUEST_CELL(BMagic_SimoonGlowPlace),
                                                   GUEST_CELL(BMagic_SimoonGlowGrow), GUEST_CELL(BMagic_SimoonGlowRise),
                                                   GUEST_CELL(BMagic_SimoonGlowEnd)};

/* D_801F07D4 */
GuestCallback g_BMagicSimoonShadowStepHandlers[4] = {
    GUEST_CELL(BMagic_SimoonShadowPlace), GUEST_CELL(BMagic_SimoonShadowGrow), GUEST_CELL(Effect_HoldShadowStep),
    GUEST_CELL(Effect_CountDownTimerCapped)};
