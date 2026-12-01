/* Shared by 2 units; verify every image after a change. */
MATCH static void Boss_RunModeEnemy4(void) {
    SYS_DISPATCH_TASK(g_BossEnemy4ModeHandlers, 1, g_Self);
}
