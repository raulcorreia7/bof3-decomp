/* area055: one source file; the bytes show no boundary inside this image. */
#include "area055_13.h"

MATCH s32 func_801F2C04(void) {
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
    g_MenuMasterStep = 6;
}

/* func_801F2C88 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_FINISH_ANSWER_MESSAGE(3);
}

/* func_801F2CB8 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_FINISH_ANSWER_MESSAGE(5);
}

MATCH void func_801F2CE8(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA055_MASTER_FAREWELL);
}

MATCH void func_801F2D2C(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA055_MASTER_FAREWELL);
}

MATCH s32 func_801F2D70(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 2;
    return 0;
}
