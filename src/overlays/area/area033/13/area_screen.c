/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area033_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_RunSubStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F3020(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F4CB0);
}

/* func_801F3158 */
MATCH static void Area_WidenActor(void) {
    u8*    work;
    Actor* work2;
    u8     timer;

    Actor_SetScreenOrigin();

    work    = SELF(u8);
    timer   = work[9];
    work[9] = timer - 1;
    work2   = SELF(Actor);
    *(s32*)(work + 0x40) += 0x2000;

    if (work2->timer == 0) {
        work2->unk_48 = 0;
        work          = SELF(u8);
        work[1]       = 3;
    }

    Area_AddActor();
}

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F3350 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F33D4 */
/* Area_RunStepAndSubStep_801F33D4 */
/* func_801F33D4 */
MATCH static void Area_RunStepAndSubStep_801F33D4(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F33FC */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F35C0 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

MATCH static void func_801F3684(void) {
    Actor* scratch;

    scratch = SELF(Actor);
    scratch->screen_y -= 0xA;
    if (scratch->screen_y < 0xC9) {
        scratch->work[0]++;
    }

    if ((D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) || g_GameStateIndex == GAME_REQUEST_MESSAGE || (g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) != 0) {
        SELF(Actor)->work[0] = 3;
    }
    func_801F3FF8(0x5C, SELF(Actor)->screen_y);
}

MATCH static void func_801F375C(void) {
    Actor* scratch;

    scratch = SELF(Actor);
    if (scratch->param.unk_0B == 0) {
        scratch->timer++;
        scratch = SELF(Actor);
        if (scratch->timer >= 0x5A) {
            scratch->param.unk_0B++;
        }
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) {
        goto bump;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto bump;
    }
    if ((g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) == 0) {
        goto done;
    }
bump:
    SELF(Actor)->work[0]++;
done:
    func_801F3FF8(0x5C, SELF(Actor)->screen_y);
}

MATCH void func_801F385C(void) {
    Actor* scratch;
    s32    armed;

    scratch = SELF(Actor);
    scratch->screen_y += 0xA;
    if (scratch->screen_y >= 0xF0) {
        scratch->work[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && (g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE) == 0) {
        armed                = 1;
        SELF(Actor)->work[0] = armed;
    }
    func_801F3FF8(0x5C, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
