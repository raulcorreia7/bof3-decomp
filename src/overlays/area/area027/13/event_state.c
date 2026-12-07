#include "area027_13.h"
#include "menu/save_data.h"

/* func_801F394C */
MATCH void Area_RunWestDropIn(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SaveData.scene_event_flags, 0);
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            Scene_SetupParty(2);
            g_SaveData.scene_event.step = 2;
            break;
        case 2:
            if (g_ScriptVars[3] == 0x10) {
                g_SaveData.scene_event_timer = 16;
                g_SaveData.scene_event.step  = 3;
            }
            break;
        case 3: {
            u16* timer = &g_SaveData.scene_event_timer;
            u8*  flag;

            if (TIMER_EXPIRED(*timer)) {
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(38), TO_COORD(56), 144);
                g_SaveData.scene_event.step = 4;
                flag                        = &g_ScriptVars[3];
                (*flag)++;
            }
        } break;
        case 4: {
            u8* flag = &g_ScriptVars[3];

            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
        } break;
    }
}
