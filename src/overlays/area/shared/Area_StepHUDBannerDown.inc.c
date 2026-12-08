/* Steps the HUD banner ten units down per frame and clears the work state
 * byte at the bottom row; without the screen-mode flag and with no message
 * or script active it loads state 1 instead, and draws the banner record
 * 0x5C at the work y coordinate.
 */
#ifndef AREA_HUD_DOWN_FUNC
#define AREA_HUD_DOWN_FUNC Area_StepHUDBannerDown
#endif
#ifndef AREA_HUD_DRAW_FN
#define AREA_HUD_DRAW_FN Area_DrawHUDBanner
#endif

/* func_801F3928 (area016, area045), func_801F385C (area033), func_801F3960 (area065), func_801F395C (area087),
 * func_801F448C (area088), func_801F39EC (area104), func_801F392C (area115), func_801F3940 (area121),
 * func_801F3898 (area151), func_801F37EC (area152) */
MATCH void AREA_HUD_DOWN_FUNC(void) {
    Actor* actor;
    s16    origin_y;

    actor           = SELF(Actor);
    origin_y        = actor->screen_y + 0xA;
    actor->screen_y = origin_y;
    if (origin_y >= SCREEN_HEIGHT) {
        actor->vars[0] = 0;
    }

    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        actor          = SELF(Actor);
        actor->vars[0] = 1;
    }

    AREA_HUD_DRAW_FN(0x5C, SELF(Actor)->screen_y);
}

#undef AREA_HUD_DOWN_FUNC
#undef AREA_HUD_DRAW_FN
