/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area151_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_UpdateSubStepByWork0(void);

MATCH void func_801F305C(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4CE8);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F338C */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F3410 */
/* Area_RunStepAndSubStep_801F3410 */
/* func_801F3410 */
MATCH void Area_RunStepAndSubStep_801F3410(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3438 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35FC */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

/* func_801F36C0 */
MATCH void Area_RaiseHUDBanner(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->screen_y -= 0xA;
    if (actor->screen_y < 0xC9) {
        actor->vars[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto force;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force;
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done;
    }
force:
    SELF(Actor)->vars[0] = 3;
done:
    Area_DrawHUDBanner(92, (SELF(Actor))->screen_y);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

/* func_801F3898 */
MATCH void Area_StepHUDBannerDown(void) {
    Actor* actor;
    /* FAKE: value pinned to v0. */
    s32    armed;

    actor = SELF(Actor);
    actor->screen_y += 0xA;
    if (actor->screen_y >= 0xF0) {
        actor->vars[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        armed                = 1;
        SELF(Actor)->vars[0] = armed;
    }
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
