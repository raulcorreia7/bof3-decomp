/* Starts the character turn on the script its scenario flag and party order select: stores facing 3 or 5 at byte 0x03, its Actor_GetTurnStep sign in param.turn_delta, arms the step timer and advances the task state. */
/* func_801CE448 (plp012, plp015, plp016, plp025, plp026, plp034, plp056) */
MATCH void PlChar_StartTurnRyu(void) {
    s32 direction;

    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_CEDAR_WOODS], 0x16)) {
        if (Party_CountOrder(PARTY_ORDER_FIELD) == 1 && !(g_GameArea.request_flags & AREA_LOAD_FLAG_SHOP)) {
            SELF(Actor)->vars[1] = 0x50;
        } else {
            SELF(Actor)->vars[1] = 0x40;
        }
    } else {
        SELF(Actor)->vars[1] = 0x41;
    }
    switch (SELF(Actor)->vars[1]) {
        case 0x50:
            direction = SELF(Actor)->direction;
            if (abs(direction - FACING_DOWN) > abs(direction - FACING_RIGHT)) {
                SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_RIGHT);
                SELF(Actor)->vars[0]          = FACING_RIGHT;
            } else {
                SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_DOWN);
                SELF(Actor)->vars[0]          = FACING_DOWN;
                SELF(Actor)->vars[1]          = 0x52;
            }
            break;
        case 0x40:
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_RIGHT);
            SELF(Actor)->vars[0]          = FACING_RIGHT;
            break;
        case 0x41:
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_DOWN);
            SELF(Actor)->vars[0]          = FACING_DOWN;
            break;
    }
    SELF(Actor)->timer = 2;
    SELF(Actor)->header.step++;
}

/* Runs one route step like PlChar_RunStepScript, but on arrival the script byte at +0x04 decides: 0x50 begins script 0x50 with code 2, any other value is selected as the script. */
/* func_801CE628 */
MATCH void PlChar_RunStepScriptRyu(void) {
    if (SELF(Actor)->direction == SELF(Actor)->vars[0]) {
        if (SELF(Actor)->vars[1] == 0x50) {
            Script_Begin(0x50, 2);
        } else {
            Script_Select(SELF(Actor)->vars[1]);
        }
        SELF(Actor)->header.step++;
    } else {
        SELF(Actor)->timer--;
        if (SELF(Actor)->timer == 0) {
            SELF(Actor)->timer     = 2;
            SELF(Actor)->direction = SELF(Actor)->direction + SELF(Actor)->param.turn_delta;
            SELF(Actor)->direction &= 7;
            Script_Request(SELF(Actor)->direction);
        }
    }
}
