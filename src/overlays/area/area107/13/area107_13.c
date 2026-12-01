/* area107: one source file; the bytes show no boundary inside this image. */
#include "area107_13.h"

/* area107's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH static void Area_WaitForBattle(void) {
    Actor* state;

    if (g_GameStateIndex == GAME_REQUEST_BATTLE) {
        state              = SELF(Actor);
        state->header.mode = 1;
    }
}

/* func_801F2C74 */
MATCH static void Area_CheckBattleCount(void) {
    if (g_GameStateIndex != GAME_REQUEST_BATTLE) {
        if (g_BattleCount % 5 != 0) {
            SELF(Actor)->header.mode = 0;
        } else {
            Game_SetScriptActive();
            SELF(Actor)->header.mode = 2;
        }
    }
}

/* func_801F2CF0 */
MATCH void Area_WaitInputToggleTide(void) {
    if (g_PadStates[0].held != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SYS_ToggleFlag(g_SceneEventFlags, 79);
        SELF(Actor)->timer       = 0x3C;
        SELF(Actor)->header.mode = 3;
    }
}

MATCH static void func_801F2D4C(void) {
    Actor* work;
    s32    timer;
    s8     step;

    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & BYTE_MASK)) {
        UI_MessageStartArea(MSG_AREA107_TIDE_LEVEL_CHANGED);
        work              = SELF(Actor);
        g_GameStateIndex  = GAME_REQUEST_MESSAGE;
        work->header.mode = 4;
    } else {
        step                     = D_801F2E58[SELF(Actor)->timer & 0x3];
        g_AreaCameraRefreshCount = 2;
        g_AreaCameraOffsetY += step * 4;
    }
}

/* func_801F2DFC */
MATCH static void Area_EndMessage(void) {
    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        Game_ClearScriptActive();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->header.mode = 0;
    }
}
