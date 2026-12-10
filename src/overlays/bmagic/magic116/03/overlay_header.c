#include "magic116_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x195;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_UtmostAttackStart, (Callback)BMagic_UtmostAttackWaitCaster, (Callback)BMagic_UtmostAttackStream,
     (Callback)BMagic_UtmostAttackEnd}
};
