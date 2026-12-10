#include "magic104_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18A;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_SiroccoStart, (Callback)BMagic_SiroccoWaitFirstRing, (Callback)BMagic_SiroccoSecondRing,
     (Callback)BMagic_SiroccoEnd}
};
