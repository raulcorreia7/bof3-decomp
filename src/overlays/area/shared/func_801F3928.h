/* Raises the panel height at +0x30 by 0xA and clears state byte 0x03 once it reaches 0xF0; sets that byte to 1 when D_801454F2 is 0, the state index is not 2 and the game script is inactive, then draws panel 0x5C. */
/* func_801F3928 (area016), func_801F3928 (area045) */
MATCH void func_801F3928(void) {
    Actor* actor;
    s32    armed;

    actor = SELF(Actor);
    actor->screen_y += 0xA;
    if (actor->screen_y >= 0xF0) {
        actor->vars[0] = 0;
    }
    if (D_801454F2 == 0 && g_GameStateIndex != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) {
        armed                = 1;
        SELF(Actor)->vars[0] = armed;
    }
    func_801F40C4(0x5C, SELF(Actor)->screen_y);
}
