/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area104_14.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_UpdateSubStepByWork0(void);

MATCH void func_801F31B0(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F6980);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F34E0 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F3564 */
/* Area_RunStepAndSubStep_801F3564 */
/* func_801F3564 */
MATCH static void Area_RunStepAndSubStep_801F3564(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* func_801F358C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3750 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

/* func_801F39EC */
MATCH void Area_StepHUDBannerDown(void) {
    SELF(Actor)->screen_y += 0xA;
    if (SELF(Actor)->screen_y >= 0xF0) {
        SELF(Actor)->vars[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        SELF(Actor)->vars[0] = 1;
    }
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
