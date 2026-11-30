/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area152_13.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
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

/* func_801F30E8 */
MATCH static void Area_WidenActor(void) {
    u8*    scratch;
    Actor* check;

    Actor_SetScreenOrigin();

    scratch = SELF(u8);
    scratch[0x09] -= 1;

    check = SELF(Actor);
    *(s32*)(scratch + 0x40) += 0x2000;

    if (check->timer == 0) {
        check->unk_48            = 0;
        SELF(Actor)->header.mode = 3;
    }

    Area_AddActor();
}

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

MATCH static void func_801F3224(void) {
    u8*    scratch;
    Actor* check;

    Actor_SetScreenOrigin();

    scratch = SELF(u8);
    scratch[0x09] -= 1;

    check = SELF(Actor);
    *(s32*)(scratch + 0x40) -= 0x2000;

    if (check->timer == 0) {
        if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
            Actor_Clear();
            return;
        }
        check->unk_48            = 0;
        SELF(Actor)->header.mode = 1;
        return;
    }

    Area_AddActor();
}

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F32E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x124, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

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

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F3550 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F4C48 + 0x13C, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

/* func_801F3614 */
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
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

#include "overlays/area/shared/Area_StepHUDBannerDown.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
