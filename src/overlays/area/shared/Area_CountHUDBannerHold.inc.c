/* Counts the hold timer at byte 0x09 up to 90 frames and flags it at byte
 * 0x0B; with the screen-mode flag, a message or a script present it steps
 * the work state, and draws the banner record 0x5C at the work y
 * coordinate.
 */
#ifndef AREA_HUD_HOLD_FUNC
#define AREA_HUD_HOLD_FUNC Area_CountHUDBannerHold
#endif
#ifndef AREA_HUD_DRAW_FN
#define AREA_HUD_DRAW_FN Area_DrawHUDBanner
#endif

/* func_801F3828 (area016, area045), func_801F375C (area033), func_801F3860 (area065), func_801F385C (area087),
 * func_801F438C (area088), func_801F38EC (area104), func_801F382C (area115), func_801F3840 (area121),
 * func_801F3798 (area151), func_801F36EC (area152) */
MATCH void AREA_HUD_HOLD_FUNC(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->param.value == 0) {
        work->timer++;
        work = SELF(Actor);
        if (work->timer >= 90) {
            work->param.value++;
        }
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto bump;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto bump;
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done;
    }
bump:
    SELF(Actor)->vars[0]++;
done:
    AREA_HUD_DRAW_FN(0x5C, SELF(Actor)->screen_y);
}

#undef AREA_HUD_HOLD_FUNC
#undef AREA_HUD_DRAW_FN
