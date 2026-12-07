/* Runs the handler that the active battler's mode selects from the module head's table. */
/* func_801EEC14 (magic010), func_801EEC14 (magic102), func_801EEC14 (magic104), func_801EEC14 (magic109), BMagic_UpdateStepHandlers
   (magic115), func_801EEC14 (magic116) */
/* func_801EEC14 */
MATCH static void BMagic_UpdateStepHandlers(void) {
    StepHandlers4 handlers;

    handlers = D_801EEC04;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}
