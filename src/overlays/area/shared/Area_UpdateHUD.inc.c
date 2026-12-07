/* Runs the HUD panel step and banner sub-step handlers. */
/* func_801F33D4 (area033), func_801F3410 (area151), func_801F34A4 (area115), func_801F34B8 (area121),
   func_801F34D4 (area087), func_801F3564 (area104), func_801F4004 (area088) */
MATCH void Area_UpdateHUD(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}
