/* Starts the turn to the nearer of directions 3 and 5; during scenario 15 it only clears the panel mode byte. */
/* func_801CFCE8 (plp267), func_801CF23C (plp257), func_801CEC60 (plp457), func_801CFAEC (plp567) */
MATCH void PlChar_StartNearestFacingTurn(void) {
    s32 to_back;
    s32 to_away;

    if (g_ScenarioState.scenario_id == SCENARIO_MYRIA_STATION) {
        g_Game.current->u.field.mode.value = 0;
    } else {
        to_back = SELF(Actor)->direction - FACING_RIGHT;
        to_back = ABS(to_back);
        to_away = SELF(Actor)->direction - FACING_DOWN;
        to_away = ABS(to_away);
        if (to_away < to_back) {
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_DOWN);
            SELF(Actor)->vars[0]          = FACING_DOWN;
        } else {
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_RIGHT);
            SELF(Actor)->vars[0]          = FACING_RIGHT;
        }
        SELF(Actor)->timer = 2;
        SELF(Actor)->header.step++;
    }
}
