#include "magic168_03.h"

/* D_801EEC04 */
BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers ALIGNED(4) = {
    {GUEST_FN(BMagic_SparkleInitQueueSound), GUEST_FN(Effect_ReplacePaletteFade), GUEST_FN(Effect_BrightenPalette),
     GUEST_FN(Effect_SparkleWait), GUEST_FN(Effect_FadePaletteOut), GUEST_FN(Effect_MarkDamagedOnZeroTick)}
};
/* D_801EEC1C */
BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers ALIGNED(4) = {
    {GUEST_FN(Effect_SparkleLaunch), GUEST_FN(Effect_SparkleGrow), GUEST_FN(Effect_SparkleFade)}
};
