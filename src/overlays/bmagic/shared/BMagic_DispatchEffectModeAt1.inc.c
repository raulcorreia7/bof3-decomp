/* Shared by 3 units; verify every image after a change. */
/* func_801EF36C (magic058), func_801EF534 (magic021), func_801EFAB8 (magic001) */
MATCH static void BMagic_DispatchEffectModeAt1(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), mode, g_Self);
}
