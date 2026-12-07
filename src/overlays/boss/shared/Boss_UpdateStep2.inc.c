/* Shared by 5 units; verify every image after a change. */
/* func_800C1A10 (boss028), func_800C1A48 (boss055), func_800C1A54 (boss036), func_800C1B58 (boss033), func_800C1BDC (boss001) */
MATCH static void Boss_UpdateStep2(void) {
    SYS_DISPATCH_TASK(g_BossStep2Handlers, step, g_Self);
}
