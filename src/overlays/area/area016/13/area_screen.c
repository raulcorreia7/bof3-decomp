/* The screen slide, zoom and HUD banner routines shared by the area overlays. */
#include "area016_13.h"

#include "overlays/area/shared/func_801F30EC.inc.c"

static void Actor_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);

#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Actor_ZoomOut.inc.c"

#include "overlays/area/shared/Actor_SetScreenOrigin.inc.c"

/* func_801F341C */
MATCH static void Area_UpdateMode_801F341C(void) {
    SYS_DISPATCH_BYTE(D_801F5114, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_NextStep.inc.c"

#include "overlays/area/shared/func_801F34A0.inc.c"

/* func_801F34C8 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Actor_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Actor_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F368C */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Actor_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_PanelSteps.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"


