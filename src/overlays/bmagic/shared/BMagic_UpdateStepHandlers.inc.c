/* Runs the handler that the active battler's mode selects from the module head's table. */
/* BMagic_UpdateStepHandlers (magic010), BMagic_UpdateStepHandlers (magic102), BMagic_UpdateStepHandlers (magic104), BMagic_UpdateStepHandlers (magic109), BMagic_UpdateStepHandlers
   (magic115), BMagic_UpdateStepHandlers (magic116) */
/* func_801EEC14 */
MATCH static void BMagic_UpdateStepHandlers(void) {
    StepHandlers4 handlers;

    handlers = D_801EEC04;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}
