/* Runs one route step's script with this image's turn facings; the body is CHAR_RUN_STEP_SCRIPT in plchar.h. */
/* func_801CE514 (plp457, plp467, plp478, plp678), func_801CEB10 (plp567), func_801CEB38 (plp578), func_801CED0C (plp247, plp267), func_801CED34 (plp278, plp27a), func_801CF23C (plp012, plp015, plp016), func_801CF330 (plp257), func_801CF438 (plp349), func_801CF838 (plp056), func_801CFA34 (plp026), func_801D0160 (plp034) */
MATCH void PlChar_RunStepScript(void) {
    CHAR_RUN_STEP_SCRIPT(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
