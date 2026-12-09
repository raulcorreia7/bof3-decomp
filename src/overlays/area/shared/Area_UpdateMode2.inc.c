/* Shared by 4 units; verify every image after a change. */
/* func_801F3A64 (area008), func_801F4500 (area033), func_801F45CC (area016), func_801F4604 (area065) */
MATCH static void Area_UpdateMode2(void) {
    SYS_DISPATCH_BYTE_CELL(g_AreaMode2ModeHandlers, SELF(Actor)->header.mode);
}
