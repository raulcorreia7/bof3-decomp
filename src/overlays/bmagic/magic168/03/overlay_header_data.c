#include "magic168_03.h"

BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers ALIGNED(4) = {{(Callback)BMagic_SparkleInitQueueSound, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette,
                                                                     (Callback)Effect_SparkleWait, (Callback)Effect_FadePaletteOut, (Callback)Effect_MarkDamagedOnZeroTick}};
BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers ALIGNED(4) = {{(Callback)Effect_SparkleLaunch, (Callback)Effect_SparkleGrow, (Callback)Effect_SparkleFade}};
