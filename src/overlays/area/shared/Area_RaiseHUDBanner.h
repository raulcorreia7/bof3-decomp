/* Steps the banner ten units up per frame, loading the work state with 3
 * at the top row; the screen-mode flag, a message or a script force the
 * same state, and the banner record 0x5C draws at the work y coordinate.
 */
/* func_801F3754 (area115), func_801F3768 (area121), func_801F3814
 * (area104), func_801F42B4 (area088) */
MATCH static void Area_RaiseHUDBanner(void) {
    Actor* actor;
    s16    origin_y;

    actor           = SELF(Actor);
    origin_y        = actor->screen_y - 0xA;
    actor->screen_y = origin_y;
    if (origin_y < 201) {
        actor->work[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.unk_0B != 0) {
        goto force;
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force;
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done;
    }
force:
    SELF(Actor)->work[0] = 3;
done:
    Area_DrawHUDBanner(0x5C, SELF(Actor)->screen_y);
}
