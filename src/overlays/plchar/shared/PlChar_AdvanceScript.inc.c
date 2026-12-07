/* Advances the character's script phase: the work byte at +0x0B selects idle (0), the select-and-advance step (1) or the finished-scene check (anything else). */
/* func_801CEC30 (plp012, plp015, plp016, plp025, plp026, plp034, plp056), func_801CED80 (plp478), func_801CF160 (plp578), func_801CF35C (plp278, plp27a), func_801CF37C (plp457), func_801CF578 (plp247), func_801CF958 (plp257), func_801CFC0C (plp678), func_801CFE28 (plp467), func_801D0208 (plp567), func_801D0404 (plp267) */
MATCH void PlChar_AdvanceScript(void) {
    u8 done;

    done = 0;
    if (SELF(Actor)->param.value != 0) {
        if (SELF(Actor)->param.value == 1) {
            if (Script_AnimStepOnce() & BYTE_MASK) {
                Script_Select(SELF(Actor)->direction);
                SELF(Actor)->param.value = 2;
            }
        } else {
            Script_AnimStepLoop();
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                done = 1;
            }
        }
    } else {
        if (Script_AnimStepOnce() & BYTE_MASK) {
            done = 1;
        }
    }
    if (done & BYTE_MASK) {
        SELF(Actor)->rotation                       = 0;
        g_Game.current->u.field.mode.unsigned_value = 0;
    }
}
