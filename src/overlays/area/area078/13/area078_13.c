/* area078: one source file; the bytes show no boundary inside this image. */
#include "area078_13.h"

/* area078's code in link order: one translation unit for the whole .text run. */

MATCH s32 func_801F2C04(void) {
    s32 bit;

    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            bit = 0x16;
            break;
        case 1:
            bit = 0x17;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = 0x1E;
    SYS_SetFlag(g_SceneFlags, bit);
}

/* func_801F2C68 */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2C70 */
MATCH static void Area_DoNothing_801F2C70(void) {
}

/* func_801F2C78 */
MATCH static void Area_AnswerSetChoiceResult(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0x2B, 0x2C);
}

/* func_801F2CB8 */
MATCH static void func_801F2CB8(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0x2B, 0x2C);
}

/* func_801F2CF8 */
MATCH static void Area_AnswerSetChoiceResult_801F2CF8(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0xA, 2);
}

/* func_801F2D38 */
MATCH static void Area_AnswerSetChoiceResult_801F2D38(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0xA, 2);
}

MATCH void func_801F2D78(void) {
    s8 choice;

    choice             = g_UIMessageChoice;
    g_UIMessageRequest = D_801F4184[choice];
    switch (choice) {
        case 0:
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.timer    = 0;
            g_ScenarioState.step     = 14;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
    }
}

#include "overlays/area/shared/Area_ActorSpawn.inc.c"
