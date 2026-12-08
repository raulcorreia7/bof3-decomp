/* Shared HUD banner slide-in, hold, and slide-out steps for area016 and area045. */
#define AREA_HUD_RAISE_FUNC func_801F3750
#define AREA_HUD_DRAW_FN    func_801F40C4
#include "overlays/area/shared/Area_RaiseHUDBanner.inc.c"

#define AREA_HUD_HOLD_FUNC func_801F3828
#define AREA_HUD_DRAW_FN   func_801F40C4
#include "overlays/area/shared/Area_CountHUDBannerHold.inc.c"

#define AREA_HUD_DOWN_FUNC func_801F3928
#define AREA_HUD_DRAW_FN   func_801F40C4
#include "overlays/area/shared/Area_StepHUDBannerDown.inc.c"
