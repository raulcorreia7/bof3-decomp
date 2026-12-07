/* Shared by 8 units; verify every image after a change. */
MATCH static void Area_UpdateSubStepByWork0(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->vars[0]);
}
