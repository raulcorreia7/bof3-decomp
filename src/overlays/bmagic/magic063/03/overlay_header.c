#include "magic063_03.h"

static EMIModuleId                                            s_BMagicModuleId = 0x167;
/* D_801EEC04 */
BMagicSuddenDeathStepHandlers g_BMagicSuddenDeathStepHandlers ALIGNED(4)       = {
    {(Callback)BMagic_SuddenDeathTargetStart, (Callback)BMagic_SuddenDeathTargetWait,
     (Callback)BMagic_SuddenDeathTargetEnd, (Callback)BMagic_SuddenDeathBurstSpawn, (Callback)Effect_EndOnZeroTick}
};
