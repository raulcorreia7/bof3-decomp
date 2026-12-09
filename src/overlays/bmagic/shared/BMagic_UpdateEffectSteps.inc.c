/* Dispatches spad-work task 1 through the module head's five-handler table. */
/* func_801EEC28 (magic004), func_801EEC28 (magic009) */
/* func_801EEC28 */
MATCH static void BMagic_UpdateEffectSteps(void) {
    BMagicEffectStepHandlers handlers;

    handlers = g_BMagicOverlayModeHandlers;
    SYS_DISPATCH_TASK_CELL(handlers.steps, mode, g_Self);
}
