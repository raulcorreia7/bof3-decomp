/* area036: one source file; the bytes show no boundary inside this image. */
#include "area036_13.h"

#include "area/map.h"

#include "overlays/area/shared/Area_EnterWyndiaTeleporter.h"

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F2C64 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x23);
}

/* func_801F2D18 */
#include "overlays/area/shared/Area_RunMode.h"

#include "overlays/area/shared/Actor_SnapToGround.h"

static void Area_DrawLightPillar(s32* pos);
#include "overlays/area/shared/Area_DrawLinkedLightPillar.h"
#include "overlays/area/shared/Area_DrawLightPillar.h"
