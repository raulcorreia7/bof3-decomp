#include "magic082_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x178;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_SteroidsStart, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette,
     (Callback)Effect_NextStep, (Callback)BMagic_SteroidsFade, (Callback)Effect_StartOnZeroTick}
};
