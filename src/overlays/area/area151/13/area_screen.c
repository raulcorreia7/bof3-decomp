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

/* func_801F3194 */
MATCH static void Area_WidenActor(void) {
    Actor* scratch;
    Actor* scratch2;
    u8     timer;

    Actor_SetScreenOrigin();

    scratch        = SELF(Actor);
    timer          = scratch->timer;
    scratch->timer = timer - 1;
    scratch2       = SELF(Actor);
    scratch->scale.x += 0x2000;

    if (scratch2->timer == 0) {
        scratch2->unk_48         = 0;
        SELF(Actor)->header.mode = 3;
    }

    Area_AddActor();
}

/* Requests an area restart when the entry changes. */
/* func_801F3210 */
MATCH static s32 Area_RequestRestartOnEntryChange(void) {
    Actor* scratch;
    u8     step;

    Actor_SetScreenOrigin();
    if (g_GameEntryState != GAME_MODE_AREA_LOAD) {
        scratch = SELF(Actor);
        step    = scratch->param.unk_0B;
        if (step == scratch->option_flags && g_GameStateIndex != GAME_REQUEST_AREA_CHANGE) {
            if (step != 1) {
                goto tail;
            }
            if (scratch->unk_18 == g_GameEntryAreaId) {
                goto tail;
            }
        }
        SELF(Actor)->unk_48      = 2;
        SELF(Actor)->timer       = 8;
        SELF(Actor)->header.mode = 4;
    }
tail:
    Area_AddActor();
}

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

/* func_801F3578 */
MATCH static void Area_SlideHUDBannerLeft(void) {
    Actor* scratch;
    u8     mode;

    scratch = SELF(Actor);
    scratch->screen_x -= 0x10;
    if ((s16)scratch->screen_x < -0x2F) {
        scratch->header.step = 0;
    }

    if (D_801454F2 != 2) {
        mode                 = 1;
        scratch              = SELF(Actor);
        scratch->header.step = mode;
    }

    Area_DrawHUD(16, SELF(Actor)->screen_x);
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F35FC */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

/* func_801F36C0 */
MATCH static void Area_RaiseHUDBanner(void) {
    Actor* scratch;

    scratch = SELF(Actor);
    scratch->screen_y -= 0xA;
    if (scratch->screen_y < 0xC9) {
        scratch->work[0]++;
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
    Actor* scratch;
    /* FAKE: value pinned to v0. */
    s32    armed;

    scratch = SELF(Actor);
    scratch->screen_y += 0xA;
    if (scratch->screen_y >= 0xF0) {
        scratch->work[0] = 0;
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
