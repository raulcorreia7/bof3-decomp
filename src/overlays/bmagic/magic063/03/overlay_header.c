#include "magic063_03.h"

static EMIModuleId                                            s_BMagicModuleId = 0x167;
/* D_801EEC04 */
BMagicSuddenDeathStepHandlers g_BMagicSuddenDeathStepHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_SuddenDeathTargetStart), GUEST_CELL(BMagic_SuddenDeathTargetWait),
     GUEST_CELL(BMagic_SuddenDeathTargetEnd), GUEST_CELL(BMagic_SuddenDeathBurstSpawn),
     GUEST_CELL(Effect_EndOnZeroTick)}
};
