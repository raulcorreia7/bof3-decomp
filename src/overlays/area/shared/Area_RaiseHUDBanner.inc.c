/* Steps the banner ten units up per frame, loading the work state with 3
 * at the top row; the screen-mode flag, a message or a script force the
 * same state, and the banner record 0x5C draws at the work y coordinate.
 */
#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3788 (area065), func_801F3784 (area087), func_801F42B4 (area088),
 * func_801F3814 (area104), func_801F3754 (area115), func_801F3768 (area121),
 * func_801F36C0 (area151), func_801F3614 (area152) */
MATCH void Area_RaiseHUDBanner(void) {
    AREA_RAISE_HUD_BANNER_BODY(Area_DrawHUDBanner);
}
