/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerPickMessage(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}
