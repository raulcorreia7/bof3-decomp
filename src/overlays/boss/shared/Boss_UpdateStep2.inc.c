/* Shared by 5 units; verify every image after a change. */
MATCH static void Boss_UpdateStep2(void) {
    SYS_DISPATCH_TASK(g_BossStep2Handlers, step, g_Self);
}
