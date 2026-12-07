/* Shared by 2 units; verify every image after a change. */
MATCH static void Boss_UpdateModeEnemy4(void) {
    SYS_DISPATCH_TASK(g_BossEnemy4ModeHandlers, mode, g_Self);
}
