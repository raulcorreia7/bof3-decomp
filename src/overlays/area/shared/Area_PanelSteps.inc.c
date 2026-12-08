/* Shared HUD banner slide-in, hold, and slide-out steps for area016 and area045. */
#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3750 (area016, area045) */
MATCH void func_801F3750(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_DrawHUDValue);
}

/* func_801F3828 (area016, area045) */
MATCH void func_801F3828(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_DrawHUDValue);
}

/* func_801F3928 (area016, area045) */
MATCH void func_801F3928(void) {
    AREA_STEP_HUD_BANNER_DOWN_BODY(Area_DrawHUDValue);
}
