/* Shared by 7 units; verify every image after a change. */
MATCH void UI_MessageAnswerSetFromAnswerMessages(void) {
    g_UIMessageState.request = g_AreaAnswerMessages[g_UIMessageChoice];
}
