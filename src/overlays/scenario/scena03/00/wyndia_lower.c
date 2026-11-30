/* scena03: wyndia lower. */
#include "scena03_00.h"
#include "area/map.h"

/* func_801FA0A4 */
MATCH static void Scene_WyndiaLowerRun(void) {
    u16 timer;

    switch (g_ScenarioState.step) {
        case 0:
            Scene_SetupParty(0);
            g_ScenarioState.step = 1;
            break;

        case 1:
            if (g_ScriptVars[0] == 4) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.timer_06 = 60;
                g_ScenarioState.step     = 2;
            }
            break;

        case 2:
            if (g_SysThreads[2].state == 0) {
                UI_MessageStartArea(MSG_SCENA03_032);
                g_GameStateIndex     = GAME_REQUEST_MESSAGE;
                g_AreaDrawFlags      = 0;
                g_ScenarioState.step = 3;
            }
            break;

        case 3:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD(45), TO_COORD(40), AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameEntryMode      = GAME_NONE;
                g_ScenarioState.step = 4;
            }
            break;

        case 4:
            if (g_SysThreads[2].state == 0) {
                g_ScriptVars[0]++;
                Game_ClearScriptActive();
                g_ScenarioState.step = 5;
            }
            break;

        case 5:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE && g_UIMessageRequest == 0x33) {
                g_ScenarioState.step = 10;
            }
            break;

        case 6:
            timer = g_ScenarioState.timer_06;
            if (timer != 0) {
                g_ScenarioState.timer_06 = timer - 1;
                break;
            }
            Game_SetScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x15);
            g_ScriptVars[0] = 1;
            Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD(45), TO_COORD(40), AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_ScenarioState.step = 7;
            break;

        case 7:
            if (g_SysThreads[2].state == 0) {
                g_ScenarioState.step = 8;
                g_ScriptVars[0]++;
            }
            break;

        case 8:
            if (g_ScriptVars[0] == 0xF) {
                g_ScriptVars[0] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.state_04 = 0;
                g_ScenarioState.step     = 0;
            }
            break;

        case 9:
            break;

        case 10:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.step = 5;
                D_80146258 &= ~0x100;
            }
            break;
    }
}
