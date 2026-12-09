#include "magic102_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x188;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_QuakeStart, (Callback)BMagic_QuakeRumble, (Callback)BMagic_QuakeHeave,
     (Callback)BMagic_QuakeEnd}
};
