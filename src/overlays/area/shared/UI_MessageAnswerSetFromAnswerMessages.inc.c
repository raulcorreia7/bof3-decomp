/* Shared by 7 units; verify every image after a change. */
/* func_801F2C04 (area057), func_801F2C54 (area049/14), func_801F2C6C (area021), func_801F2C70 (area193), func_801F2CB0 (area150), func_801F3D90 (area042), func_801F59DC (area077) */
MATCH void UI_MessageAnswerSetFromAnswerMessages(void) {
    g_UIMessageState.request = g_AreaAnswerMessages[g_UIMessageChoice];
}
