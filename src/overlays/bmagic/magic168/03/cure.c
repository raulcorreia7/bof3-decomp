#include "magic168_03.h"

#include "overlays/bmagic/shared/BMagic_SparkleUpdate.inc.c"

#include "overlays/bmagic/shared/BMagic_SparkleInitQueueSound.inc.c"

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.inc.c"

#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EF158 */
#include "overlays/bmagic/shared/Effect_SparkleWaitFade.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleUpdateMode.inc.c"

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

#include "overlays/bmagic/shared/Effect_SparkleStep.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleSteps.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleDraw.inc.c"

/* func_801EFFFC */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleClear.inc.c"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x1B2};

/* D_801EEC04 */
BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SparkleInitQueueSound, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette,
     (Callback)Effect_SparkleWait, (Callback)Effect_FadePaletteOut, (Callback)Effect_MarkDamagedOnZeroTick}
};
/* D_801EEC1C */
BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers ALIGNED(4) = {
    {(Callback)Effect_SparkleLaunch, (Callback)Effect_SparkleGrow, (Callback)Effect_SparkleFade}
};
