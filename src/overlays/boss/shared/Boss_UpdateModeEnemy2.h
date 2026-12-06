/* Shared by 12 units; verify every image after a change. */
MATCH static void Boss_UpdateModeEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossModeEnemy2Handlers, mode, g_Self);
}
