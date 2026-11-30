/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area016_13.h"

#include "overlays/area/shared/func_801F30EC.h"

static void Actor_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

#include "overlays/area/shared/Area_WidenActor.h"

#include "overlays/area/shared/Area_RequestRestartOnEntryChange.h"

#include "overlays/area/shared/Actor_ZoomOut.h"

#include "overlays/area/shared/Actor_SetScreenOrigin.h"

/* func_801F341C */
MATCH static void Area_RunMode_801F341C(void) {
    SYS_DISPATCH_BYTE(D_801F5114, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.h"

#include "overlays/area/shared/func_801F34A0.h"

/* func_801F34C8 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/Actor_SlideScreenLeft.h"

#include "overlays/area/shared/Actor_SlideScreenX.h"

#include "overlays/area/shared/Area_Update.h"

#include "overlays/area/shared/Area_SlideHUDBannerLeft.h"

/* func_801F368C */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[0]);
}

#include "overlays/area/shared/Actor_SetScreenBottom.h"

#include "overlays/area/shared/func_801F3750.h"

#include "overlays/area/shared/func_801F3828.h"

#include "overlays/area/shared/func_801F3928.h"

#include "overlays/area/shared/Area_DrawHUDSprite.h"

#include "overlays/area/shared/Area_DrawHUD.h"

#include "overlays/area/shared/Area_DrawGradientDiamond.h"
