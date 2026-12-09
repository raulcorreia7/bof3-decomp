#include "magic082_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x178;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_FN(BMagic_SteroidsStart), GUEST_FN(Effect_ReplacePaletteFade), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(Effect_NextStep), GUEST_FN(BMagic_SteroidsFade), GUEST_FN(Effect_StartOnZeroTick)}
};
