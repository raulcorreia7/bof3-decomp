/* Runs the HUD panel step and banner sub-step handlers. */
/* func_801F3364 (area152), func_801F34D8 (area065) */
MATCH static void Area_UpdateHUD(void) {
    Area_RunStep();
    Area_RunSubStep();
}
