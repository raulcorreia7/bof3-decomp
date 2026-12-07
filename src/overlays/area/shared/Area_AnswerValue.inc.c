/* Shared by 2 units; verify every image after a change. */
MATCH static s32 Area_AnswerSelectValue(void) {
    WorldMap_SelectAnswerValue(0xFFFF, 0x64, 0x65);
}

/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerSelectValue_801F2C44(void) {
    WorldMap_SelectAnswerValue(0xFFFF, 0xC8, 0xC9);
}

/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerPickMessage(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}
