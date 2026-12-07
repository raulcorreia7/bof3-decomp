/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area121_14.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);

MATCH static void func_801F3104(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F64D8);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_NarrowActorOrClear.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F3434 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F34B8 */
/* Area_RunStepAndSubStep_801F34B8 */
/* func_801F34B8 */
MATCH static void Area_RunStepAndSubStep_801F34B8(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* func_801F34E0 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F36A4 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
