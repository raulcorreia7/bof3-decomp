/* magic071: code that recurs in other battle magic overlays. */
#include "magic071_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.h"

#include "overlays/bmagic/shared/Effect_SparkleRunMode.h"

#include "overlays/bmagic/shared/Effect_SparkleStep.h"

#include "overlays/bmagic/shared/Effect_SparkleLaunch.h"

#include "overlays/bmagic/shared/Effect_SparkleGrow.h"

#include "overlays/bmagic/shared/Effect_SparkleFade.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawRays.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawWedges.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawDisc.h"
