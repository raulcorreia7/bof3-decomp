/* Shared by 4 units; verify every image after a change. */
MATCH static void Boss_UpdateModeEnemy3(void) {
    SYS_DISPATCH_TASK(g_BossEnemy3ModeHandlers, mode, g_Self);
}
