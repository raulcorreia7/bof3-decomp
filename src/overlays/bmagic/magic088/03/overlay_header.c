#include "magic088_03.h"

static EMIModuleId s_BMagicModuleId                          = 0x17C;
/* D_801EEC04 */
GuestCallback      g_BMagicOverlayModeHandlers[7] ALIGNED(4) = {
    GUEST_CELL(BMagic_MolassesStart),  GUEST_CELL(BMagic_MolassesTintOn),  GUEST_CELL(BMagic_MolassesDarken),
    GUEST_CELL(Effect_Pause),          GUEST_CELL(BMagic_MolassesLighten), GUEST_CELL(BMagic_MolassesApply),
    GUEST_CELL(Effect_StartOnZeroTick)};
