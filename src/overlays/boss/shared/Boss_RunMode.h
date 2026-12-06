/* Shared by 34 units; verify every image after a change. */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, mode, g_Self);
}
