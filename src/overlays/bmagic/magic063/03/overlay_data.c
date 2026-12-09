#include "magic063_03.h"

/* D_801F0400 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_SuddenDeathTargetRun)};
GuestCallback D_801F0404[2] ALIGNED(4)                 = {GUEST_CELL(BMagic_SuddenDeathBurstUpdate),
                                                          GUEST_CELL(BMagic_SuddenDeathOrbitUpdate)};
