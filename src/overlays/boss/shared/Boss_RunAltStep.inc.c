/* Shared by 5 units; verify every image after a change. */
/* func_800C1A10 (boss028), func_800C1A48 (boss055), func_800C1A54 (boss036), func_800C1B58 (boss033), func_800C1BDC (boss001) */
MATCH static void Boss_RunAltStep(void) {
    SYS_DISPATCH_TASK(g_BossAltStepHandlers, step, g_Self);
}
