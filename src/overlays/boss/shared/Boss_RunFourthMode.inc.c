/* Shared by 2 units; verify every image after a change. */
/* func_800C1EB0 (boss008), func_800C2FF4 (boss025) */
MATCH static void Boss_RunFourthMode(void) {
    SYS_DISPATCH_TASK(g_BossFourthModeHandlers, mode, g_Self);
}
