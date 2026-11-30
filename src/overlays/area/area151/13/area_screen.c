/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area151_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F305C(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4CE8);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F338C */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F3410 */
/* Area_RunStepAndSubStep_801F3410 */
/* func_801F3410 */
MATCH static void Area_RunStepAndSubStep_801F3410(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3438 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35FC */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

/* func_801F36C0 */
MATCH static void Area_RaiseHUDBanner(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->screen_y -= 0xA;
    if (actor->screen_y < 0xC9) {
        actor->work[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) {
        goto force;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force;
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done;
    }
force:
    SELF(Actor)->work[0] = 3;
done:
    Area_DrawHUDBanner(92, (SELF(Actor))->screen_y);
}

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

/* func_801F3898 */
MATCH static void Area_StepHUDBannerDown(void) {
    Actor* actor;
    /* FAKE: value pinned to v0. */
    s32    armed;

    actor = SELF(Actor);
    actor->screen_y += 0xA;
    if (actor->screen_y >= 0xF0) {
        actor->work[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        armed                = 1;
        SELF(Actor)->work[0] = armed;
    }
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
