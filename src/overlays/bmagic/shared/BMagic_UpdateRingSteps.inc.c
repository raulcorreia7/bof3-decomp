/* Dispatches spad-work task 1 through the module head's ring table. */
/* func_801EEC24 (magic065), func_801EEC24 (magic117), func_801EEC24 (magic154) */
/* func_801EEC24 */
MATCH static void BMagic_UpdateRingSteps(void) {
    BMagicRingStepHandlers table;

    table = g_BMagicOverlayModeHandlers;
    SYS_DISPATCH_TASK_CELL(table.steps, mode, g_Self);
}
