#include "magic162_03.h"

/* D_801EEC04 */
BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers ALIGNED(4) = {
    {GUEST_CELL(BMagic_SparkleInitQueueSound), GUEST_CELL(Effect_ReplacePaletteFade),
     GUEST_CELL(Effect_BrightenPalette), GUEST_CELL(Effect_SparkleWait), GUEST_CELL(Effect_FadePaletteOut),
     GUEST_CELL(Effect_MarkDamagedOnZeroTick)}
};
/* D_801EEC1C */
BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers ALIGNED(4) = {
    {GUEST_CELL(Effect_SparkleLaunch), GUEST_CELL(Effect_SparkleGrow), GUEST_CELL(Effect_SparkleFade)}
};
