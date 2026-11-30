/* area055: one source file; the bytes show no boundary inside this image. */
#include "area055_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerMasterWisdomFruit(void) {
    if (MENU_SELECTION_IDLE()) {
        if ((Item_Count(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT, 0) & HALF_MASK) != 0) {
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT, 1, 0);
            g_UIMessageRequest = MSG_AREA055_MASTER_ITEM_RECEIVED;
            return;
        }
        g_UIMessageRequest = MSG_AREA055_MASTER_NO_ITEM;
    } else {
        g_UIMessageRequest = MSG_AREA055_MASTER_FAREWELL;
    }
    g_MenuMasterStep = MASTER_STEP_APPLY_MODE;
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CE8 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA055_MASTER_FAREWELL);
}

/* func_801F2D2C */
MATCH static void Area_AnswerMasterFarewell_801F2D2C(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA055_MASTER_FAREWELL);
}

/* func_801F2D70 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 2;
    return 0;
}
