/* Shared by 4 units; verify every image after a change. */
MATCH static void Area_RunMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaMode2ModeHandlers, SELF(Actor)->header.mode);
}
