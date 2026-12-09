/* Shared by 21 units; verify every image after a change. */
/* func_801F2C04 (area047, area048, area067, area088, area107, area132, area134, area139, area143, area149), func_801F2C40 (area042), func_801F2C64 (area111), func_801F2C90 (area145), func_801F2CA0 (area075), func_801F2CC4 (area052), func_801F2D18 (area036), func_801F2D90 (area146), func_801F2DA4 (area068), func_801F2EA0 (area116), func_801F2FD0 (area059), func_801F3070 (area100), func_801F30A8 (area032), func_801F3350 (area033), func_801F338C (area151), func_801F3420 (area115), func_801F3434 (area121), func_801F3450 (area087), func_801F3454 (area065), func_801F34E0 (area104), func_801F3A24 (area198), func_801F3E14 (area112), func_801F4178 (area045) */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE_CELL(g_AreaModeHandlers, SELF(Actor)->header.mode);
}
