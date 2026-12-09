/* Dispatches the stored handler in slot 2 of the effect handler table for the work battler. */
/* func_801EF1F0, func_801EFFBC */
MATCH void Effect_DispatchStep(void) {
    BMagicBreathStepHandlers handlers;

    handlers = g_BMagicEffectStepHandlers;
    SYS_DISPATCH_TASK_CELL(handlers.steps, step, g_Self);
}
