#include "area045_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
#define AREA_REGION_TABLE  D_801F51BC
#define AREA_REGION_COUNT  11
#define AREA_MAP_POINTS    D_801F4DA4
#define AREA_SPOT_TABLE    D_801F531C
#define AREA_SPOT_FISH     D_801F531D
#define AREA_SPOT_COUNT    3
#define AREA_SPOT_STRIDE   5
#define AREA_SPOT_FISH_MAX 5
#define AREA_MANILLO_NAME  D_801F532C
#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2EEC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepByCellCode.inc.c"

#include "overlays/area/shared/func_801F3060.inc.c"

#include "overlays/area/shared/func_801F30EC.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F341C */
MATCH static void Area_UpdateMode_801F341C(void) {
    SYS_DISPATCH_BYTE(D_801F534C, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorNextStep.inc.c"

void func_801F34C8(void); /* extern */
void func_801F368C(void); /* extern */
#include "overlays/area/shared/func_801F34A0.inc.c"

MATCH void func_801F34C8(void) {
    SYS_DISPATCH_BYTE(D_801F5354, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

MATCH void func_801F368C(void) {
    SYS_DISPATCH_BYTE(D_801F5364, SELF(Actor)->vars[0]);
}

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_PanelSteps.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"
