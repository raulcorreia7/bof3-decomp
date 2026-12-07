/* area036: one source file; the bytes show no boundary inside this image. */
#include "area036_13.h"

#include "area/map.h"

#include "overlays/area/shared/Area_EnterWyndiaTeleporter.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F2C64 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x23);
}

/* func_801F2D18 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawLinkedLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"
