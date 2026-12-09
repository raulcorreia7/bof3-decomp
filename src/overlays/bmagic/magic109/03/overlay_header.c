#include "magic109_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x18F;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_SwirlStart), GUEST_CELL(BMagic_SwirlGrow), GUEST_CELL(BMagic_SwirlHold),
     GUEST_CELL(BMagic_SwirlShrink)}
};
