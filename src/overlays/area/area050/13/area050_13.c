/* area050: one source file; the bytes show no boundary inside this image. */
#include "area050_13.h"

MATCH s32 func_801F2C04(void) {
    u16 request;

    if (MENU_SELECTION_ARMED()) {
        request = 0x84;
    } else if (D_801454F3 < 0x1E) {
        request = 0x83;
    } else {
        request            = 0x82;
        g_UIMessageRequest = request;
        return;
    }
    g_UIMessageRequest = request;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CC0 */
MATCH static s32 Area_AnswerComeBackAnytime(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA050_COME_BACK_ANYTIME);
}

/* func_801F2D04 */
MATCH static void Area_AnswerComeBackAnytime_801F2D04(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA050_COME_BACK_ANYTIME);
}

/* func_801F2D48 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(8, 37, 0x10);
    Area_CellSetCode(8, 38, 0x10);
    Area_CellSetCode(8, 39, 0x10);
    Area_CellSetCode(8, 40, 0x10);
}

/* func_801F2DA0 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 4;
    return 0;
}
