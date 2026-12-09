#include "magic054_03.h"

/* D_801EEC04 */
BMagicHowlingStepHandlers g_BMagicHowlingStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_HowlingStart), GUEST_FN(Effect_Hit), GUEST_FN(Effect_StartPlaying),
     GUEST_FN(Effect_WaitThenDamage)}
};
/* D_801EEC14 */
BMagicHowlingChildStepHandlers g_BMagicHowlingChildStepHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_HowlingChildStart), GUEST_FN(BMagic_HowlingChildOut), GUEST_FN(BMagic_HowlingChildHold),
     GUEST_FN(BMagic_HowlingChildBack), GUEST_FN(BMagic_HowlingChildEnd), GUEST_FN(Effect_TickDownAndClear)}
};
