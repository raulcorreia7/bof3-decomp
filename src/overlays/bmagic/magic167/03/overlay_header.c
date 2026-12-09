#include "magic167_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x1B1;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_LastResortStart), GUEST_FN(Effect_PreparePalette), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(Effect_Pause), GUEST_FN(BMagic_LastResortFadeDown), GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
