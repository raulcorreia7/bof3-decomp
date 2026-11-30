/* area113: one source file; the bytes show no boundary inside this image. */
#include "area113_13.h"

/* area113's code in link order: one translation unit for the whole .text run. */

MATCH s32 func_801F2C04(void) {
    u16 request;

    if (MENU_SELECTION_ARMED()) {
        request = 4;
    } else if (D_801454EC < 6) {
        request = 3;
    } else {
        request            = 2;
        g_UIMessageRequest = request;
        return;
    }
    g_UIMessageRequest = request;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* func_801F2C60 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_FINISH_ANSWER_MESSAGE(3);
}

/* func_801F2C90 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_FINISH_ANSWER_MESSAGE(5);
}

/* func_801F2CC0 */
MATCH static s32 Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA113_MASTER_FAREWELL);
}

/* func_801F2D04 */
MATCH static void Area_AnswerMasterFarewell_801F2D04(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA113_MASTER_FAREWELL);
}

/* func_801F2D48 */
MATCH static void Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = SCENE_EVENT_MASTER;
    g_SceneEventState.selection = 6;
}
