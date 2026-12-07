/* Dispatches spad-work task 1 through the module head's five-handler table. */
/* BMagic_UpdateTaskSteps (magic068), BMagic_UpdateTaskSteps (magic099), BMagic_UpdateTaskSteps (magic132) */
/* func_801EEC18 */
MATCH static void BMagic_UpdateTaskSteps(void) {
    StepHandlers5 handlers;

    handlers = D_801EEC04;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}
