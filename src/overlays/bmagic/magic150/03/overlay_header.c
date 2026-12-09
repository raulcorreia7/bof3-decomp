#include "magic150_03.h"

static EMIModuleId s_BMagicModuleId                          = 0x1A9;
/* D_801EEC04 */
GuestCallback      g_BMagicOverlayModeHandlers[7] ALIGNED(4) = {
    GUEST_CELL(BMagic_EyeBeamStart), GUEST_CELL(BMagic_EyeBeamCharge), GUEST_CELL(BMagic_EyeBeamWaitSparks),
    GUEST_CELL(BMagic_EyeBeamWiden), GUEST_CELL(BMagic_EyeBeamFire),   GUEST_CELL(BMagic_EyeBeamShrink),
    GUEST_CELL(Effect_StartPlaying)};
