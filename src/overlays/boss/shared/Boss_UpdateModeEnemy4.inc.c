/* Shared by 2 units; verify every image after a change. */
/* func_800C1EB0 (boss008), func_800C2FF4 (boss025) */
MATCH static void Boss_UpdateModeEnemy4(void) {
    SYS_DISPATCH_TASK(g_BossEnemy4ModeHandlers, mode, g_Self);
}
