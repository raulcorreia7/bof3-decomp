/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFF, 0x64, 0x65);
}

/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerSelectValue_801F2C44(void) {
    Area_WorldMapSelectAnswerValue(0xFFFF, 0xC8, 0xC9);
}

/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerPickMessage(void) {
    g_UIMessageState.request = g_AreaAnswerMessages[g_UIMessageChoice];
}
