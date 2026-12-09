#include "magic063_03.h"

static EMIModuleId                                            s_BMagicModuleId = 0x167;
/* D_801EEC04 */
BMagicSuddenDeathStepHandlers g_BMagicSuddenDeathStepHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_SuddenDeathTargetStart), GUEST_FN(BMagic_SuddenDeathTargetWait),
     GUEST_FN(BMagic_SuddenDeathTargetEnd), GUEST_FN(BMagic_SuddenDeathBurstSpawn), GUEST_FN(Effect_EndOnZeroTick)}
};
