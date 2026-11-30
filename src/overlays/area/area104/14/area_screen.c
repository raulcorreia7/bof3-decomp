/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area104_14.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_RunStep(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH void func_801F31B0(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F6980);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F34E0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F3564 */
/* Area_RunStepAndSubStep_801F3564 */
/* func_801F3564 */
MATCH static void Area_RunStepAndSubStep_801F3564(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F358C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

/* func_801F36CC */
MATCH static void Area_SlideHUDBannerLeft(void) {
    SELF(Actor)->screen_x -= 0x10;
    if ((s16)SELF(Actor)->screen_x < -0x2F) {
        SELF(Actor)->header.step = 0;
    }

    if (D_801454F2 != 2) {
        SELF(Actor)->header.step = 1;
    }

    Area_DrawHUD(16, SELF(Actor)->screen_x);
}

/* func_801F3750 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/Area_RaiseHUDBanner.h"

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

/* func_801F39EC */
MATCH static void Area_StepHUDBannerDown(void) {
    SELF(Actor)->screen_y += 0xA;
    if (SELF(Actor)->screen_y >= 0xF0) {
        SELF(Actor)->work[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        SELF(Actor)->work[0] = 1;
    }
    Area_DrawHUDBanner(92, SELF(Actor)->screen_y);
}

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
