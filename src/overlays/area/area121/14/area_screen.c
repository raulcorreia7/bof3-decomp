/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area121_14.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

static void Actor_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

MATCH static void func_801F3104(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(D_801F64D8);
}

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Area_NarrowActorOrClear.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F3434 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

/* Area_RunStepAndSubStep_801F34B8 */
/* Area_RunStepAndSubStep_801F34B8 */
/* func_801F34B8 */
MATCH static void Area_RunStepAndSubStep_801F34B8(void) {
    Area_RunStep();
    Area_RunSubStep();
}

/* func_801F34E0 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F36A4 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/Area_RaiseHUDBanner.h"

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

#include "overlays/area/shared/Area_StepHUDBannerDown.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
