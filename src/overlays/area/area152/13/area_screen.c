/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area152_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_RunSubStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH void func_801F2FB0(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4C3C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F32E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x124, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

/* Area_RunStepAndSubStep_801F3364 */
/* Area_RunStepAndSubStep_801F3364 */
/* func_801F3364 */
MATCH static void Area_RunStepAndSubStep_801F3364(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F338C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x12C, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F3550 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x13C, SELF(Actor)->vars[0]);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

/* func_801F3614 */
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
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
