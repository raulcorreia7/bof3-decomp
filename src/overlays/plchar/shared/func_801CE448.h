/* Starts the character turn on the script its scenario flag and party order select: stores facing 3 or 5 at byte 0x03, its Actor_GetTurnStep sign in param.turn_delta, arms the step timer and advances the task state. */
/* func_801CE448 (plp012, plp015, plp016, plp025, plp026, plp034, plp056) */
MATCH static void func_801CE448(void) {
    s32 direction;

    if (SYS_TestFlag(g_SceneFlagRows[1], 0x16)) {
        if (Party_CountOrder(PARTY_ORDER_FIELD) == 1 && !(g_GameRequestFlags & AREA_LOAD_FLAG_SHOP)) {
            SELF(Actor)->work[1] = 0x50;
        } else {
            SELF(Actor)->work[1] = 0x40;
        }
    } else {
        SELF(Actor)->work[1] = 0x41;
    }
    switch (SELF(Actor)->work[1]) {
        case 0x50:
            direction = SELF(Actor)->direction;
            if (abs(direction - FACING_DOWN) > abs(direction - FACING_RIGHT)) {
                SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_RIGHT);
                SELF(Actor)->work[0]          = FACING_RIGHT;
            } else {
                SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_DOWN);
                SELF(Actor)->work[0]          = FACING_DOWN;
                SELF(Actor)->work[1]          = 0x52;
            }
            break;
        case 0x40:
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_RIGHT);
            SELF(Actor)->work[0]          = FACING_RIGHT;
            break;
        case 0x41:
            SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_DOWN);
            SELF(Actor)->work[0]          = FACING_DOWN;
            break;
    }
    SELF(Actor)->timer = 2;
    SELF(Actor)->header.step++;
}
