/* Shared by 7 units; verify every image after a change. */
MATCH static void UI_MessageAnswerSetFromAnswerMessages(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}
