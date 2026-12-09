#include "magic102_03.h"

static EMIModuleId                                 s_BMagicModuleId = 0x188;
/* D_801EEC04 */
BMagicCastStepHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_QuakeStart), GUEST_CELL(BMagic_QuakeRumble), GUEST_CELL(BMagic_QuakeHeave),
     GUEST_CELL(BMagic_QuakeEnd)}
};
