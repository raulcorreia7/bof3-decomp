#include "magic109_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18F;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_SwirlStart, (Callback)BMagic_SwirlGrow, (Callback)BMagic_SwirlHold,
     (Callback)BMagic_SwirlShrink}
};
