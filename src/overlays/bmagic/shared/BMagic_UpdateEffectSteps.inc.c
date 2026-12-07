/* Dispatches spad-work task 1 through the module head's five-handler table. */
/* BMagic_UpdateEffectSteps (magic004), BMagic_UpdateEffectSteps (magic009) */
/* func_801EEC28 */
MATCH static void BMagic_UpdateEffectSteps(void) {
    StepHandlers5 handlers;

    handlers = D_801EEC04;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}
