#include "area027_13.h"
#include "menu/save_data.h"

/* func_801F394C */
MATCH void Area_DropInEvent2(void) {
    switch (g_SceneEventState.step) {
        case 0:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneEventFlags, 0);
                g_SceneEventState.step = 1;
            }
            break;
        case 1:
            Scene_SetupParty(2);
            g_SceneEventState.step = 2;
            break;
        case 2:
            if (g_ScriptVars[3] == 0x10) {
                D_801448EE             = 16;
                g_SceneEventState.step = 3;
            }
            break;
        case 3: {
            u16* timer = &g_SaveData.scene_event_timer;
            u8*  flag;

            if (TIMER_EXPIRED(*timer)) {
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(38), TO_COORD(56), 144);
                g_SceneEventState.step = 4;
                flag                   = &g_ScriptVars[3];
                (*flag)++;
            }
        } break;
        case 4: {
            u8* flag = &g_ScriptVars[3];

            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SceneEventFlags, 0);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
        } break;
    }
}
