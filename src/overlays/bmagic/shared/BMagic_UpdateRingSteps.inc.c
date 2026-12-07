/* Dispatches spad-work task 1 through the module head's ring table. */
/* BMagic_UpdateRingSteps (magic065), BMagic_UpdateRingSteps (magic117), BMagic_UpdateRingSteps (magic154) */
/* func_801EEC24 */
MATCH static void BMagic_UpdateRingSteps(void) {
    StepHandlers4 table;

    table = D_801EEC04;
    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}
