/* Shared by 2 units; verify every image after a change. */
MATCH static void Area_AnswerSelectMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x68);
}
