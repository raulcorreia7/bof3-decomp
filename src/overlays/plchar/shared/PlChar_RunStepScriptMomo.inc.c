/* Runs the route step script of Momo with its fixed turn facings. */
/* func_801CE514 (plp567, plp578), func_801CE730 (plp457) */
MATCH void PlChar_RunStepScriptMomo(void) {
    CHAR_RUN_STEP_CASES(FACING_DOWN, 0x41, FACING_RIGHT, 0x40);
}
