#include "magic167_03.h"

static EMIModuleId                                     s_BMagicModuleId = 0x1B1;
/* D_801EEC04 */
BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_LastResortStart, (Callback)Effect_PreparePalette, (Callback)Effect_BrightenPalette,
     (Callback)Effect_Pause, (Callback)BMagic_LastResortFadeDown, (Callback)Effect_MarkDamagedOnZeroTick}
};
