#include "magic167_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x1B1;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {GUEST_CELL(BMagic_LastResortStart), GUEST_CELL(Effect_PreparePalette), GUEST_CELL(Effect_BrightenPalette),
     GUEST_CELL(Effect_Pause), GUEST_CELL(BMagic_LastResortFadeDown), GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
