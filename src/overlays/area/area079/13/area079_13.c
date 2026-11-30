/* area079: one source file; the bytes show no boundary inside this image. */
#include "area079_13.h"

/* func_801F2C34 */
MATCH static void Area_AnswerSetChoiceResult(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(1, 0x14);
}

/* func_801F2C74 */
MATCH static void Area_AnswerSetChoiceResult_801F2C74(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(1, 0x14);
}

/* func_801F2CB4 */
MATCH static void Area_AnswerPickScript(void) {
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[3] = 1;
            break;
        case 1:
            g_ScriptVars[3] = 2;
            break;
        case 2:
            g_ScriptVars[3] = 3;
            break;
        case 3:
            g_ScriptVars[3] = 4;
            break;
        case 4:
            g_ScriptVars[3] = 5;
            break;
        case 5:
            g_ScriptVars[3] = 6;
            break;
    }
}

MATCH static void func_801F2D20(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageRequest = D_801F4C70[choice];
    switch (choice) {
        case 0:
            g_ScriptVars[3] = 11;
            break;
        case 1:
            g_ScriptVars[3] = 12;
            break;
        case 2:
            g_ScriptVars[3] = 13;
            break;
        case 3:
            g_ScriptVars[3] = 14;
            break;
        case 4:
            g_ScriptVars[3] = 15;
            break;
        case 5:
            g_ScriptVars[3] = 16;
            break;
    }
}

/* func_801F2DA4 */
MATCH static void Area_AnswerPickScript_801F2DA4(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 8;
            break;
        case 1:
            g_ScriptVars[0] = 9;
            break;
    }
}

/* func_801F2DE4 */
MATCH static void Area_AnswerPickScript_801F2DE4(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 5;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E24 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[1]);
}

MATCH static void func_801F2E68(void) {
    FIELD(u8, g_Self, 0x0Au) = 0x40;
    FIELD(u8, g_Self, 0x04u) = 1;
    g_Game.current->u.field.unk_122 -= 2;
}

MATCH static void func_801F2EA8(void) {
    Actor* work;

    work = g_Self;
    if (work->unk_0A != 0) {
        work->pos.x.fixed += D_801F4C84[work->unk_0A & 0xF] << 11;
        work->pos.y.fixed -= D_801F4C84[work->unk_0A & 0xF] << 11;
        work->unk_0A -= 1;
        g_GameState->u.field.unk_122 -= 2;
    } else {
        work->work[1] = 0;
    }
}
