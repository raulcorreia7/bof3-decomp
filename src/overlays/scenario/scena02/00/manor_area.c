/* scena02: manor area. */
#include "scena02_00.h"
#include "area/map.h"

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F82F4 */
MATCH void Scene_ManorAreaPart1Run(void) {
    switch (g_ScenarioState.step) {
        case 0:
            Game_SetScriptActive();
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_048, 1);
            break;
        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xBE) {
                    g_ScenarioState.step = 2;
                }
                if (g_ScriptVars[0] == 0xBF) {
                    g_ScenarioState.step = 5;
                }
            }
            break;
        case 2:
            g_ScriptVars[0]      = 0;
            g_ScenarioState.step = 3;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, 0x110000, 0x3E0000, 0x88);
            g_GamePrevSelection = 0x11;
            g_GameFlags |= 0x80;
            break;
        case 3:
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SCENARIO_RETURN_TO_START();
            if (SYS_TestFlag(g_SceneFlags, 0x3A) == 0) {
                g_ScriptVars[1] = 0;
            } else {
                g_ScriptVars[1] = 1;
            }
            break;
    }
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F8538 */
MATCH void Scene_ManorAreaPart2Run(void) {
    switch (g_ScenarioState.step) {
        case 0:
            g_ScriptVars[2] = 5;
            Scene_SetupParty(6);
            g_ScenarioState.step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x21) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA02_022, 3);
            }
            break;
        case 3:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]      = 0;
                g_ScriptVars[0]      = 0;
                g_ScenarioState.step = 4;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(38), TO_COORD(25), AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_GamePrevSelection = 0x11;
                g_GameFlags |= 0x80;
            }
            break;
        case 4:
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            break;
    }
}
