/* Grows the actor's horizontal scale by 8192 fixed-point units per frame while
 * counting the timer down; at zero it clears the reset flag and moves the
 * handler to mode 3.
 */
/* func_801F30E8 (area152), func_801F3158 (area033), func_801F3194 (area151), func_801F3224 (area016, area045), func_801F3228 (area115), func_801F323C (area121), func_801F3258 (area087), func_801F325C (area065), func_801F32E8 (area104), func_801F3D88 (area088) */
MATCH void Area_WidenActor(void) {
    Actor* work;
    Actor* reload;
    u8     timer;

    Area_SetScreenOrigin();

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer - 1;
    reload      = SELF(Actor);
    work->scale.x += 8192;

    if (reload->timer == 0) {
        reload->scale_flag       = 0;
        SELF(Actor)->header.mode = 3;
    }

    Area_AddActor();
}

/* Outside a game-entry state 1, when the work step byte no longer matches
 * the option flags, or a step-1 actor no longer matches the entry
 * area id, arms the restart: byte 0x48 with 2, byte 0x09 with 8 and handler
 * state 4.
 */
/* func_801F3164 (area152), func_801F31D4 (area033), func_801F3210 (area151), func_801F32A0 (area016, area045), func_801F32A4 (area115), func_801F32B8 (area121), func_801F32D4 (area087), func_801F32D8 (area065), func_801F3364 (area104), func_801F3E04 (area088) */
MATCH void Area_RequestRestartOnEntryChange(void) {
    Actor* work;
    u8     step;

    Area_SetScreenOrigin();
    if (g_GameEntryState != GAME_MODE_AREA_LOAD) {
        work = SELF(Actor);
        step = work->param.value;
        if (step == work->option_flags && g_GameStateIndex != GAME_REQUEST_AREA_CHANGE) {
            if (step != 1) {
                goto tail; /* skips the arming stores: run the step only */
            }
            if (work->args[0] == g_GameArea.request_area_id) {
                goto tail; /* skips the arming stores: run the step only */
            }
        }
        SELF(Actor)->scale_flag  = 2;
        SELF(Actor)->timer       = 8;
        SELF(Actor)->header.mode = 4;
    }
tail:
    Area_AddActor();
}
