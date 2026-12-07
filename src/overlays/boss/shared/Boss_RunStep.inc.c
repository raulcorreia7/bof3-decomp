/* Shared by 19 units; verify every image after a change. */
MATCH static void Boss_RunStep(void) {
    SYS_DISPATCH_TASK(g_BossStepHandlers, step, g_Self);
}
