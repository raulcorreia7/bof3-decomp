/* area061: one source file; the bytes show no boundary inside this image. */
#include "area061_13.h"

MATCH static s32 Area_AnswerMasterApprenticeOffer(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        g_Zenny            = 0;
        g_UIMessageRequest = MSG_AREA061_MASTER_OFFER_APPRENTICE;
    } else {
        g_UIMessageRequest = MSG_AREA061_MASTER_ASK_QUIT;
        g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
    }
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

MATCH static void Area_AnswerMasterComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

MATCH static void Area_AnswerMasterComeBackStronger_801F2CF4(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 1;
    return 0;
}
