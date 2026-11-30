/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area121_14.h"

#include "overlays/area/shared/WorldMap_SelectKeyScript.h"

MATCH void func_801F3104(void) {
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

MATCH void func_801F3434(void) {
    SYS_DISPATCH_BYTE(D_801F67D8, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

MATCH void func_801F34B8(void) {
    func_801F34E0();
    func_801F36A4();
}

MATCH void func_801F34E0(void) {
    SYS_DISPATCH_BYTE(D_801F67E0, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

MATCH void func_801F36A4(void) {
    SYS_DISPATCH_BYTE(D_801F67F0, SELF(Actor)->unk_03);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/Area_RaiseHUDBanner.h"

#include "overlays/area/shared/Area_CountHUDBannerHold.h"

#include "overlays/area/shared/Area_StepHUDBannerDown.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
