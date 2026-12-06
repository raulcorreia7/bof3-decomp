/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area033_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH void func_801F3020(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4CB0);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F3350 */
#include "overlays/area/shared/Area_RunMode.h"

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F33D4 */
/* Area_RunStepAndSubStep_801F33D4 */
/* func_801F33D4 */
MATCH void Area_RunStepAndSubStep_801F33D4(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}

/* func_801F33FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F35C0 */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.h"

#include "overlays/area/shared/Actor_SetScreenBottom.h"

/* func_801F3684 */
MATCH void Area_HUDBoxSlideIn(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->screen_y -= 0xA;
    if (actor->screen_y < 0xC9) {
        actor->vars[0]++;
    }

    if ((D_801454F2 != 0 && SELF(Actor)->param.value != 0) || g_GameStateIndex == GAME_REQUEST_MESSAGE || (g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) != 0) {
        SELF(Actor)->vars[0] = 3;
    }
    Area_WorldMapDrawHUD(0x5C, SELF(Actor)->screen_y);
}

/* func_801F375C */
MATCH void Area_HUDBoxHold(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->param.value == 0) {
        work->timer++;
        work = SELF(Actor);
        if (work->timer >= 0x5A) {
            work->param.value++;
        }
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto bump;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto bump;
    }
    if ((g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) == 0) {
        goto done;
    }
bump:
    SELF(Actor)->vars[0]++;
done:
    Area_WorldMapDrawHUD(0x5C, SELF(Actor)->screen_y);
}

/* func_801F385C */
MATCH void Area_HUDBoxSlideOut(void) {
    Actor* actor;
    s32    armed;

    actor = SELF(Actor);
    actor->screen_y += 0xA;
    if (actor->screen_y >= 0xF0) {
        actor->vars[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && (g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) == 0) {
        armed                = 1;
        SELF(Actor)->vars[0] = armed;
    }
    Area_WorldMapDrawHUD(0x5C, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
