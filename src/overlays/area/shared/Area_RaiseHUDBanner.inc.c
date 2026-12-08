/* Steps the banner ten units up per frame, loading the work state with 3
 * at the top row; the screen-mode flag, a message or a script force the
 * same state, and the banner record 0x5C draws at the work y coordinate.
 */
#ifndef AREA_HUD_RAISE_FUNC
#define AREA_HUD_RAISE_FUNC Area_RaiseHUDBanner
#endif
#ifndef AREA_HUD_DRAW_FN
#define AREA_HUD_DRAW_FN Area_DrawHUDBanner
#endif

/* func_801F3750 (area016, area045), func_801F3684 (area033), func_801F3788 (area065), func_801F3784 (area087),
 * func_801F42B4 (area088), func_801F3814 (area104), func_801F3754 (area115), func_801F3768 (area121),
 * func_801F36C0 (area151), func_801F3614 (area152) */
MATCH void AREA_HUD_RAISE_FUNC(void) {
    Actor* actor;
    s16    origin_y;

    actor           = SELF(Actor);
    origin_y        = actor->screen_y - 0xA;
    actor->screen_y = origin_y;
    if (origin_y < 201) {
        actor->vars[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto force;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force;
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done;
    }
force:
    SELF(Actor)->vars[0] = 3;
done:
    AREA_HUD_DRAW_FN(0x5C, SELF(Actor)->screen_y);
}

#undef AREA_HUD_RAISE_FUNC
#undef AREA_HUD_DRAW_FN
