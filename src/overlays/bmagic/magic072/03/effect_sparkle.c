/* magic072: code that recurs in other battle magic overlays. */
#include "magic072_03.h"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleUpdateMode.inc.c"

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

#include "overlays/bmagic/shared/Effect_SparkleStep.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleSteps.inc.c"

#include "overlays/bmagic/shared/Effect_SparkleDraw.inc.c"


