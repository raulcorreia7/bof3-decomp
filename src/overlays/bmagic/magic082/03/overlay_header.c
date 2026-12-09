#include "magic082_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x178;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_SteroidsStart), GUEST_CELL(Effect_ReplacePaletteFade), GUEST_CELL(Effect_BrightenPalette),
     GUEST_CELL(Effect_NextStep), GUEST_CELL(BMagic_SteroidsFade), GUEST_CELL(Effect_StartOnZeroTick)}
};
