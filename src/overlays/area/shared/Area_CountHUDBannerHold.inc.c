/* Counts the hold timer at byte 0x09 up to 90 frames and flags it at byte
 * 0x0B; with the screen-mode flag, a message or a script present it steps
 * the work state, and draws the banner record 0x5C at the work y
 * coordinate.
 */
#include "overlays/area/shared/Area_HUDBannerSteps.inc.c"

/* func_801F3860 (area065), func_801F385C (area087), func_801F438C (area088),
 * func_801F38EC (area104), func_801F382C (area115), func_801F3840 (area121),
 * func_801F3798 (area151), func_801F36EC (area152) */
MATCH void Area_CountHUDBannerHold(void) {
    AREA_COUNT_HUD_BANNER_HOLD_BODY(Area_DrawHUDBanner);
}
