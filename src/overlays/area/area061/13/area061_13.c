/* area061: one source file; the bytes show no boundary inside this image. */
#include "area061_13.h"
#include "menu/save_data.h"

/* func_801F2C04 */
MATCH static void Area_AnswerMasterApprenticeOffer(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        g_SaveData.zenny         = 0;
        g_UIMessageState.request = MSG_AREA061_MASTER_OFFER_APPRENTICE;
    } else {
        g_UIMessageState.request = MSG_AREA061_MASTER_ASK_QUIT;
        g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
    }
}

/* Area_RingSlotsStart */
/* func_801F2C50 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F2C80 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CB0 */
MATCH static void Area_AnswerMasterComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

/* func_801F2CF4 */
MATCH static void Area_AnswerMasterComeBackStronger_801F2CF4(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

/* func_801F2D38 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 1;
    return 0;
}

u8 g_AreaExits[12] = {45, 17, 16, 0, 0, 37, 0, 39, 1, 5, 4, 0};

u8 g_AreaSetupStream[32] = {183, 1, 16, 1, 18, 6, 0, 0, 0, 0, 0, 0, 255, 255, 16, 2, 71, 0, 3, 3, 0, 18, 1, 16, 6, 0, 0, 8, 192, 0, 255, 0};

u8* g_AreaScripts[1] = {g_AreaScripts};

u8 g_AreaDefTarget0[560] = {
    3, 0, 224, 255, 112, 0,   176, 255, 224, 255, 128, 255, 176, 255, 32,  0,   112, 0,   176, 255, 32,  0,   128, 255, 176, 255, 0,   0,   0,   0,   0,   240, 28,  202, 28,  253, 16,  202, 16,  253,
    3, 0, 176, 255, 80,  0,   176, 255, 192, 255, 160, 255, 176, 255, 224, 255, 112, 0,   176, 255, 224, 255, 128, 255, 176, 255, 0,   0,   0,   0,   0,   240, 39,  209, 36,  246, 28,  202, 28,  253,
    3, 0, 80,  0,   80,  0,   176, 255, 32,  0,   112, 0,   176, 255, 64,  0,   160, 255, 176, 255, 32,  0,   128, 255, 176, 255, 0,   0,   0,   0,   0,   240, 4,   209, 16,  202, 7,   246, 16,  253,
    3, 0, 160, 255, 32,  0,   176, 255, 160, 255, 208, 255, 176, 255, 176, 255, 80,  0,   176, 255, 192, 255, 160, 255, 176, 255, 0,   0,   0,   0,   0,   240, 43,  220, 43,  236, 39,  209, 36,  246,
    3, 0, 96,  0,   32,  0,   176, 255, 80,  0,   80,  0,   176, 255, 96,  0,   208, 255, 176, 255, 64,  0,   160, 255, 176, 255, 0,   0,   0,   0,   0,   240, 1,   220, 4,   209, 1,   236, 7,   246,
    3, 0, 208, 255, 96,  255, 0,   0,   48,  0,   96,  255, 0,   0,   224, 255, 128, 255, 176, 255, 32,  0,   128, 255, 176, 255, 0,   0,   14,  241, 74,  250, 199, 103, 185, 103, 199, 84,  185, 84,
    3, 0, 224, 255, 128, 255, 176, 255, 192, 255, 160, 255, 176, 255, 208, 255, 96,  255, 0,   0,   160, 255, 144, 255, 0,   0,   70,  247, 192, 243, 138, 250, 200, 84,  215, 84,  200, 103, 215, 103,
    3, 0, 32,  0,   128, 255, 176, 255, 48,  0,   96,  255, 0,   0,   64,  0,   160, 255, 176, 255, 96,  0,   144, 255, 0,   0,   66,  9,   115, 244, 238, 249, 183, 83,  183, 103, 168, 83,  168, 103,
    3, 0, 192, 255, 160, 255, 176, 255, 160, 255, 208, 255, 176, 255, 160, 255, 144, 255, 0,   0,   128, 255, 208, 255, 0,   0,   29,  243, 154, 247, 154, 251, 216, 84,  231, 84,  216, 103, 231, 103,
    3, 0, 64,  0,   160, 255, 176, 255, 96,  0,   144, 255, 0,   0,   96,  0,   208, 255, 176, 255, 128, 0,   208, 255, 0,   0,   111, 13,  183, 249, 255, 249, 167, 83,  167, 103, 152, 83,  152, 103,
    3, 0, 128, 255, 208, 255, 0,   0,   160, 255, 208, 255, 176, 255, 128, 255, 32,  0,   0,   0,   160, 255, 32,  0,   176, 255, 220, 240, 65,  0,   213, 250, 119, 103, 119, 84,  104, 103, 104, 84,
    3, 0, 128, 0,   208, 255, 0,   0,   128, 0,   32,  0,   0,   0,   96,  0,   208, 255, 176, 255, 96,  0,   32,  0,   176, 255, 17,  15,  0,   0,   157, 250, 151, 103, 136, 103, 151, 83,  136, 83,
    3, 0, 128, 0,   32,  0,   0,   0,   96,  0,   96,  0,   0,   0,   96,  0,   32,  0,   176, 255, 80,  0,   80,  0,   176, 255, 21,  14,  151, 6,   57,  252, 135, 103, 120, 103, 135, 83,  120, 83,
    3, 0, 96,  0,   96,  0,   0,   0,   48,  0,   144, 0,   0,   0,   80,  0,   80,  0,   176, 255, 32,  0,   112, 0,   176, 255, 66,  9,   141, 11,  238, 249, 119, 103, 104, 103, 119, 84,  104, 84};

AreaDefRow g_AreaDefRows[1] = {{{14, 0, 1, 0}, g_AreaDefTarget0}};

u8 g_AreaSetupChain0[12] = {208, 0, 255, 255, 208, 8, 128, 21, 255, 0, 0, 0};

u8* g_AreaSetupLists[1] = {g_AreaSetupChain0};

Callback g_AreaSteps[5] = {Area_AnswerMasterApprenticeOffer, Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5, Area_AnswerMasterComeBackStronger, Area_AnswerMasterComeBackStronger_801F2CF4};

AreaLoad g_AreaLoad = {g_AreaSetupStream, g_AreaSetupLists, g_AreaDefRows, NULL, g_AreaScripts, NULL, NULL, NULL, g_AreaExits, NULL, NULL, NULL, 0, 0, 0, 0, g_AreaSteps, NULL, NULL, NULL};
