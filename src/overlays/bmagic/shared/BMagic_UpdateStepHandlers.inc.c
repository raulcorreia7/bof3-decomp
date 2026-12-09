/* Runs the handler that the active battler's mode selects from the module head's table. */
/* func_801EEC14 (magic010), func_801EEC14 (magic102), func_801EEC14 (magic104), func_801EEC14 (magic109), func_801EEC14
   (magic115), func_801EEC14 (magic116) */
/* func_801EEC14 */
MATCH static void BMagic_UpdateStepHandlers(void) {
    BMagicCastStepHandlers handlers;

    handlers = g_BMagicOverlayModeHandlers;
    SYS_DISPATCH_TASK_CELL(handlers.steps, mode, g_Self);
}
