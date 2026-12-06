/* area003: one source file; the bytes show no boundary inside this image. */
#include "area003_13.h"

/* func_801F2C04 */
MATCH static void UI_MessageAnswerOpen(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA003_MASTER_ACCEPT_APPRENTICE, MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CA8 */
MATCH static void Area_AnswerMasterComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* func_801F2CEC */
MATCH static void Area_AnswerMasterComeBackStronger_801F2CEC(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ClearCellCodes.inc.c"

/* func_801F2D88 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(85, 28, 0xC0);
    Area_CellSetCode(85, 29, 0xC0);
    Area_CellSetCode(84, 28, 0xA1);
    Area_CellSetCode(84, 29, 0xA1);
}

/* func_801F2DE0 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 0;
    return 0;
}
