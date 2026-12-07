#include "engine/game/00/game_00.h"
#include "menu/save_data.h"

/* func_801A802C */
MATCH void Scene_RunInn(void) {
    u16 id;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Game_SetScriptActive();
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(0, 1);
            g_SaveData.scene_event.step = 2;
            break;
        case 2:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
            g_SaveData.scene_event.step = 3;
            break;
        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_SaveData.scene_event.step = 10;
            break;
        case 5:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_SetScriptActive();
            g_SaveData.scene_event.step = 6;
            break;
        case 6:
            D_8014865C                  = -2;
            D_80148698                  = 1;
            g_GameEntryState            = GAME_MODE_SHOP;
            g_MenuStep.step             = 0;
            D_80148699                  = 0;
            g_SaveData.scene_event.step = 7;
            break;
        case 7:
            if (g_GameEntryState != GAME_MODE_FIELD) {
                break;
            }
            g_SaveData.scene_event.step = 10;
            break;
        case 10:
            id = g_SaveData.scene_event.selection;
            if ((u8)id != GAME_NONE) {
                MESSAGE_START_WAIT(id);
            }
            g_SaveData.scene_event.step = 11;
            break;
        case 11:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step      = 0;
            g_SaveData.scene_event.selection = 0;
            break;
        case 20:
            Game_SetScriptActive();
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_SaveData.scene_event.step = 21;
            break;
        case 21:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(0, 1);
            g_SaveData.scene_event.step = 22;
            break;
        case 22:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
            g_SaveData.scene_event.step = 23;
            break;
        case 23:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            D_8014865C                  = -2;
            D_80148698                  = 1;
            g_GameEntryState            = GAME_MODE_SHOP;
            g_MenuStep.step             = 0;
            D_80148699                  = 0;
            g_SaveData.scene_event.step = 6;
            break;
    }
}
