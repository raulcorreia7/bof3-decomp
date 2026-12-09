/* Shared by 19 units; verify every image after a change. */
/* func_801CF564 (plp349), func_801CF650 (plp478), func_801CF878 (plp27a, plp457), func_801CFA30 (plp578), func_801CFA74 (plp247), func_801CFAFC (plp015), func_801CFC2C (plp278), func_801CFCF8 (plp012), func_801CFE54 (plp257), func_801CFF20 (plp025), func_801D026C (plp034), func_801D0324 (plp467), func_801D04DC (plp678), func_801D05A8 (plp016), func_801D0704 (plp567), func_801D07D0 (plp056), func_801D0900 (plp267), func_801D09CC (plp026) */
MATCH static void PlChar_UpdateCharacterRouteMode(void) {
    CALL_GUEST(g_PlCharRouteModeHandlers[SELF(Actor)->script_section])();
}

/* Shared by 19 units; verify every image after a change. */
/* func_801CF5A8 (plp349), func_801CF694 (plp478), func_801CF8BC (plp27a, plp457), func_801CFA74 (plp578), func_801CFAB8 (plp247), func_801CFB40 (plp015), func_801CFC70 (plp278), func_801CFD3C (plp012), func_801CFE98 (plp257), func_801CFF64 (plp025), func_801D02B0 (plp034), func_801D0368 (plp467), func_801D0520 (plp678), func_801D05EC (plp016), func_801D0748 (plp567), func_801D0814 (plp056), func_801D0944 (plp267), func_801D0A10 (plp026) */
MATCH static void PlChar_UpdateCharacterMode(void) {
    CALL_GUEST(g_PlCharCharacterModeHandlers[SELF(Actor)->script_section])();
}
