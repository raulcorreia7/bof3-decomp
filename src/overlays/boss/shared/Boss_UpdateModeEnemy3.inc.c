/* Shared by 4 units; verify every image after a change. */
/* func_800C1C58 (boss002), func_800C1D88 (boss025), func_800C1DC4 (boss008), func_800C1EA0 (boss036) */
MATCH static void Boss_UpdateModeEnemy3(void) {
    SYS_DISPATCH_TASK(g_BossEnemy3ModeHandlers, mode, g_Self);
}
