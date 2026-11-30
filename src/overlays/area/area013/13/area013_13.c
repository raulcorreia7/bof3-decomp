/* area013: one source file; the bytes show no boundary inside this image. */
#include "area013_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerPickMessageScript(void) {
    s8 state;

    state              = g_UIMessageChoice;
    g_UIMessageRequest = ((u16*)(D_801F2E3C + 0x1508u))[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 0x0A;
            break;
        case 1:
            g_ScriptVars[0] = 0x14;
            break;
        default:
            return;
    }
}

/* func_801F2C54 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(57, 3, 0);
    Area_CellSetCode(58, 3, 0);
    Area_CellSetCode(57, 2, 0);
    Area_CellSetCode(58, 2, 0);
}

/* func_801F2CAC */
MATCH static void Area_SkipScriptUnlessNina(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_NINA_ADULT) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 0xC);
    }
}

MATCH static void func_801F2CEC(void) {
    Actor* work = SELF(Actor);
    s32    diff = TO_COORD(28) + COORD_HALF - work->pos.x.fixed;

    work->direction      = diff >= 0 ? 3 : 7;
    g_ScriptState->steps = abs(diff) / 0x8000;
    if (g_ScriptState->steps != 0) {
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
}

MATCH static void func_801F2D88(void) {
    Actor* work = SELF(Actor);

    work->direction      = FACING_UP;
    g_ScriptState->steps = abs(TO_COORD(2) - work->pos.y.fixed) / 0x8000;
    if (g_ScriptState->steps != 0) {
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
}

/* func_801F2E18 */
MATCH static void Area_RotateActorDirection(void) {
    Actor* actor;

    actor            = SELF(Actor);
    actor->direction = (actor->direction + 1) & 0x7;
}
