/* Lowers the panel height by 0xA, advances the actor state when it drops below 0xC9, forces the state to 3 when the game script is active or the state index is 2, then draws panel 0x5C. */
/* func_801F3750 (area016), func_801F3750 (area045) */

MATCH void func_801F3750(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->screen_y -= 0xA;
    if (actor->screen_y < 0xC9) {
        actor->vars[0]++;
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto force; /* skips the 0x100 test: force state byte 0x03 */
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto force; /* skips the 0x100 test: force state byte 0x03 */
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done; /* skips the forced write: panel `0x5C` draws next */
    }
force:
    SELF(Actor)->vars[0] = 3;
done:
    func_801F40C4(0x5C, SELF(Actor)->screen_y);
}

/* Counts the step timer up and moves the stage byte on after 0x5A frames, steps the actor state when the game script is active or the state index is 2, then draws panel 0x5C. */
/* func_801F3828 (area016), func_801F3828 (area045) */
MATCH void func_801F3828(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->param.value == 0) {
        work->timer++;
        work = SELF(Actor);
        if (work->timer >= 0x5A) {
            work->param.value++;
        }
    }

    if (D_801454F2 != 0 && SELF(Actor)->param.value != 0) {
        goto bump; /* skips the 0x100 test: advance state byte 0x03 */
    }
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        goto bump; /* skips the 0x100 test: advance state byte 0x03 */
    }
    if (GAME_SCRIPT_ACTIVE() == 0) {
        goto done; /* skips the advance: panel `0x5C` draws next */
    }
bump:
    SELF(Actor)->vars[0]++;
done:
    func_801F40C4(0x5C, SELF(Actor)->screen_y);
}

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
