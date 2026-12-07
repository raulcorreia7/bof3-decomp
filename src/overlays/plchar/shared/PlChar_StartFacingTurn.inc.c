/* Starts the turn to the nearer of facings 3 and 5: stores that facing and its Actor_GetTurnStep sign, sets the timer byte to 2 and advances the task state; on scenario 15 it only clears the panel mode byte. */
/* func_801CE664 (plp478), func_801CEA44 (plp578), func_801CEC40 (plp278, plp27a), func_801CEE5C (plp247), func_801CF4F0 (plp678), func_801CF70C (plp467) */
MATCH void PlChar_StartFacingTurn(void) {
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
