/* Dispatches spad-work task 1 through the module head's five-handler table. */
/* func_801EEC18 (magic068), func_801EEC18 (magic099), func_801EEC18 (magic132) */
/* func_801EEC18 */
MATCH static void BMagic_UpdateTaskSteps(void) {
    BMagicEffectStepHandlers handlers;

    handlers = g_BMagicOverlayModeHandlers;
    SYS_DISPATCH_TASK_CELL(handlers.steps, mode, g_Self);
}
