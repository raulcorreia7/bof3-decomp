/* Shared by 3 units; verify every image after a change. */
MATCH static void BMagic_DispatchEffectModeAt1(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), mode, g_Self);
}
