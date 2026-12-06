/* magic072: code that recurs in other battle magic overlays. */
#include "magic072_03.h"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.h"

#include "overlays/bmagic/shared/Effect_SparkleUpdateMode.h"

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

#include "overlays/bmagic/shared/Effect_SparkleStep.h"

#include "overlays/bmagic/shared/Effect_SparkleLaunch.h"

#include "overlays/bmagic/shared/Effect_SparkleGrow.h"

#include "overlays/bmagic/shared/Effect_SparkleFade.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawRays.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawWedges.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawDisc.h"
