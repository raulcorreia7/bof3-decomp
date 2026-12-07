/* Shared by 2 units; verify every image after a change. */
/* func_801F2C80 (area192), func_801F2F18 (area191) */
MATCH static void Area_AnswerSelectMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x68);
}

/* Clears the message request and, with no menu selection pending, marks
 * the scene scripted and moves it to step 0x14.
 */
/* func_801F2F40, func_801F2CA8 */
MATCH static void Area_SceneResumeAfterMessage(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0x14;
    }
}
