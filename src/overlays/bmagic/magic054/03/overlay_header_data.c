#include "magic054_03.h"

/* D_801EEC04 */
BMagicHowlingStepHandlers g_BMagicHowlingStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_HowlingStart), GUEST_CELL(Effect_Hit), GUEST_CELL(Effect_StartPlaying),
     GUEST_CELL(Effect_WaitThenDamage)}
};
/* D_801EEC14 */
BMagicHowlingChildStepHandlers g_BMagicHowlingChildStepHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_HowlingChildStart), GUEST_CELL(BMagic_HowlingChildOut), GUEST_CELL(BMagic_HowlingChildHold),
     GUEST_CELL(BMagic_HowlingChildBack), GUEST_CELL(BMagic_HowlingChildEnd), GUEST_CELL(Effect_TickDownAndClear)}
};
