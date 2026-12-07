/* area193: one source file; the bytes show no boundary inside this image. */
#include "area193_13.h"
#include "menu/save_data.h"

/* func_801F2C70 */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

MATCH void func_801F2C9C(void) {
    g_UIMessageState.request = D_801F3A08[g_UIMessageChoice];
    if (g_UIMessageChoice == 1) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F2CFC */
MATCH static void Area_RefillWaterJugs(void) {
    g_UIMessageState.request = D_801F3A10[g_UIMessageChoice];
    if (g_UIMessageChoice == 1) {
        Item_Add(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG, 16 - (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG, 0), 0);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    }
}

/* func_801F2D70 */
MATCH static void Area_AnswerPickRecordPair_801F2D70(void) {
    Actor* record;

    record = g_ScriptWorkRecord;
    MESSAGE_REQUEST_CLEAR();
    record->args[0] = D_801F3A18[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection byte after the 0x18 store; the
     * compiler keeps the first load without a barrier (pure-C best 0x48/0x58). */
    FAKE_BARRIER();
    record->args[1] = D_801F3A19[g_UIMessageChoice * 2];
}

MATCH static void func_801F2DC8(void) {
    struct SelectionPair {
        u16 first;
        u16 second;
    };

    struct MessageSelections {
        struct SelectionPair pair[3];
    } table;

    s32 selection;

    selection                = g_UIMessageChoice;
    table                    = *(struct MessageSelections*)D_801F2C04;
    g_UIMessageState.request = table.pair[selection].first;
    /* FAKE: Retail stores the first field before it loads the second. */
    FAKE_ORDER_FENCE();
    g_SaveData.scene_event.step = table.pair[selection].second;
}

MATCH static void func_801F2E38(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        Game_SetScriptActive();
        g_CurrentActor->unk_7E += 1;
    }
}

MATCH void func_801F2EA0(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            break;
        case 10:
            MESSAGE_START_WAIT(MSG_AREA193_ASK_LEAVE_DESERT);
            g_SaveData.scene_event.step = 0xB;
            break;
        case 12:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                u8* flag;

                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1200), TO_COORD(0x17FF), FACING_UP_RIGHT);
                g_SaveData.return_point.facing = FACING_UP_RIGHT;
                g_SaveData.desert.reserve      = 0xF0;
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.desert.clock     = 0;
                g_SaveData.desert.days      = 0;
                D_80146880                  = 0;
                D_80146881                  = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
                flag                        = &g_ScenarioState.flags_01;
                *flag |= 1;
            }
            break;
        case 14:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_WORLD_MAP, TO_COORD(0x16), TO_COORD(0x15), FACING_RIGHT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 16:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                MESSAGE_START_WAIT(SYS_TestFlag(&g_Scenario2Flags[0x60], 3) ? 0x25 : 0x20);
                g_SaveData.scene_event.step = 0x15;
            }
            break;
        case 21:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                SND_XAStartStream(0, 1);
                g_SaveData.scene_event.step = 0x16;
            }
            break;
        case 22:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                u8* flags;

                g_ScriptVars[0] = 1;
                SND_BGMStart(0x95, BGM_CUE_LEVEL_DEFAULT, 0x10);
                UI_ModeSet(UI_MODE_FADE_IN);
                flags           = &g_Scenario2Flags[0x60];
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                SYS_ClearFlag(flags, 3);
                SYS_ClearFlag(flags + 0x30, 0x8A);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

MATCH bool func_801F315C(s32 entry_x, s32 entry_y) {
    if ((entry_x == TO_COORD(1) + COORD_HALF) || (entry_y == TO_COORD(1) + COORD_HALF) || (entry_x == TO_COORD(51) + COORD_HALF) || (entry_y == TO_COORD(51) + COORD_HALF)) {
        Scene_StartEvent(0x39, 0xA);
        return 1;
    }
    return 0;
}

MATCH static void func_801F31C0(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 138)) {
        g_SaveData.scene_event.mode = 0x39;
        g_AreaDrawFlags             = 0;
        g_SaveData.scene_event.step = 0x14;
    } else {
        g_GameRequestType = UI_MODE_FADE_IN;
    }
}

u8 g_AreaExits[12] = {9, 8, 23, 0, 0, 74, 128, 65, 0, 1, 7, 0};

u8 g_AreaUnk2C[8] = {29, 24, 136, 1, 23, 128, 1, 0};

u8 g_AreaSetupStream[192] = {85,  0,  2,   3,   3,   0,   29,  0,  22, 4,   2, 0,   1,   0,   25,  3,   1,  0,   176, 1,  26, 1, 23,  6,   0, 0,   0,   0,   0,   0,  255, 255,
                             179, 1,  30,  1,   25,  6,   0,   0,  0,  1,   0, 1,   255, 255, 240, 0,   14, 241, 2,   0,  7,  2, 198, 0,   1, 1,   5,   26,  5,   25, 4,   2,
                             0,   24, 255, 255, 1,   253, 241, 2,  3,  23,  2, 198, 0,   1,   1,   5,   26, 0,   26,  6,  0,  0, 24,  0,   8, 253, 7,   2,   198, 0,  1,   1,
                             5,   26, 0,   26,  4,   2,   0,   24, 0,  8,   4, 254, 254, 3,   2,   209, 0,  1,   1,   0,  32, 0, 23,  4,   2, 0,   2,   0,   26,  2,  254, 240,
                             0,   15, 249, 14,  241, 2,   3,   23, 2,  198, 0, 1,   1,   5,   26,  0,   26, 6,   0,   0,  24, 0, 8,   253, 7, 2,   198, 0,   1,   1,  5,   26,
                             0,   26, 4,   2,   0,   24,  0,   8,  4,  254, 3, 2,   209, 0,   1,   1,   0,  32,  0,   23, 4,  2, 0,   2,   0, 26,  2,   254, 255, 0,  0,   0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[32] = {161, 5, 14, 9, 1, 0, 83, 14, 7, 1, 0, 83, 14, 10, 1, 0, 83, 14, 7, 1, 0, 83, 162, 227, 5, 56, 228, 226, 0, 8, 255, 0};

u8 g_AreaScript2[16] = {202, 0, 255, 147, 0, 20, 159, 227, 27, 226, 0, 26, 240, 11, 0, 0};

u8 g_AreaScript3[8] = {244, 0, 192, 0, 255, 0, 0, 0};

u8 g_AreaScript4[32] = {161, 3, 14, 9, 1, 0, 83, 14, 7, 1, 0, 83, 14, 10, 1, 0, 83, 14, 7, 1, 0, 83, 2, 236, 1, 162, 56, 228, 226, 0, 8, 255};

u8* g_AreaScripts[5] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

u8 g_AreaScript14_0[8] = {51, 7, 4, 8, 0, 1, 2, 0};

u8 g_AreaScript14_1[4] = {195, 3, 4, 4};

u8 g_AreaScript14_2[4] = {195, 5, 6, 7};

u8 g_AreaScript14_3[8] = {3, 7, 128, 128, 8, 9, 10, 0};

u8 g_AreaScript14_4[8] = {3, 7, 128, 128, 11, 12, 13, 0};

u8 g_AreaScript14_5[64] = {160, 0, 13, 26, 128, 28, 0,  24, 161, 1, 227, 1,  162, 14, 29,  0, 0,  82, 14, 1, 0,  0,  82, 95, 95, 227, 2,   162, 147, 0, 38,  159,
                           161, 7, 14, 29, 0,   0,  82, 14, 1,   0, 0,   82, 217, 88, 227, 6, 14, 29, 0,  0, 82, 14, 1,  0,  0,  82,  227, 7,   160, 0, 216, 0};

u8 g_AreaScript14_6[52] = {13, 25, 128, 29, 128, 24,  161, 2, 14,  29, 0, 0,   82, 14, 1, 0, 0,  82, 161, 4, 228, 200, 3,   130, 14,  101,
                           0,  0,  227, 4,  162, 228, 161, 6, 200, 1,  2, 162, 14, 29, 0, 0, 82, 14, 1,   0, 0,   82,  161, 0,   239, 0};

u8 g_AreaScript14_7[48] = {13, 27,  128, 29, 128, 24,  161, 2,   14,  29,  0, 0,  82, 14, 1, 0,  0,  82, 161, 3, 147, 0,   38, 159,
                           14, 101, 0,   0,  253, 227, 3,   228, 162, 161, 7, 14, 29, 0,  0, 82, 14, 1,  0,   0, 82,  161, 0,  239};

u8 g_AreaScript14_8[8] = {217, 98, 82, 228, 84, 162, 255, 0};

u8 g_AreaScript14_9[4] = {255, 0, 0, 0};

u8 g_AreaScript14_10[28] = {13, 26, 128, 28, 0, 24, 218, 98, 82, 228, 84, 98, 82, 228, 84, 227, 21, 98, 82, 228, 84, 227, 22, 160, 0, 239, 0, 0};

u8 g_AreaScript14_11[12] = {13, 25, 128, 29, 128, 24, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_12[12] = {13, 27, 128, 29, 128, 24, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_13[36] = {160, 0, 13, 26, 128, 28, 0, 24, 161, 1, 218, 227, 33, 98, 82, 228, 84, 98, 82, 228, 84, 88, 227, 34, 162, 98, 82, 228, 84, 240, 160, 0, 239, 0, 0, 0};

u8 g_AreaScript14_14[16] = {13, 25, 128, 29, 128, 24, 161, 2, 98, 82, 228, 84, 161, 0, 239, 0};

u8 g_AreaScript14_15[16] = {13, 27, 128, 29, 128, 24, 161, 2, 98, 82, 228, 84, 161, 0, 239, 0};

u8 g_AreaScript14_16[48] = {160, 0,   13, 26,  128, 28, 0,   24, 161, 1,   218, 227, 38, 162, 148, 5,   35, 159, 98,  82, 228, 84, 162, 161,
                            4,   227, 39, 147, 0,   35, 159, 98, 82,  228, 84,  227, 40, 98,  82,  228, 84, 240, 160, 0,  239, 0,  0,   0};

u8 g_AreaScript14_17[16] = {13, 25, 128, 29, 128, 24, 161, 2, 140, 148, 159, 161, 0, 239, 0, 0};

u8 g_AreaScript14_18[16] = {13, 27, 128, 29, 128, 24, 161, 2, 140, 148, 159, 161, 0, 239, 0, 0};

u8* g_AreaScripts14[19] = {g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,  g_AreaScript14_6,
                           g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13,
                           g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18};

u8 g_AreaCameraScript0[12] = {244, 3, 96, 0, 244, 1, 96, 32, 162, 239, 0, 0};

u8* g_AreaCameraScripts[1] = {g_AreaCameraScript0};

u8 g_AreaDefTarget0[800] = {
    12, 0, 240, 255, 224, 255, 64,  254, 16,  0,   224, 255, 64,  254, 240, 255, 32,  0,   64,  254, 16,  0,   32,  0,   64,  254, 0,   0,   0,   0,   0,   240, 35, 94,  27, 94,  35, 80,  27, 80,
    12, 0, 224, 255, 240, 255, 64,  254, 240, 255, 224, 255, 64,  254, 224, 255, 16,  0,   64,  254, 240, 255, 32,  0,   64,  254, 0,   0,   0,   0,   0,   240, 38, 91,  35, 94,  38, 83,  35, 80,
    12, 0, 32,  0,   240, 255, 64,  254, 32,  0,   16,  0,   64,  254, 16,  0,   224, 255, 64,  254, 16,  0,   32,  0,   64,  254, 0,   0,   0,   0,   0,   240, 24, 91,  24, 83,  27, 94,  27, 80,
    12, 0, 240, 255, 0,   0,   0,   254, 240, 255, 0,   0,   64,  254, 16,  0,   0,   0,   0,   254, 16,  0,   0,   0,   64,  254, 0,   0,   0,   240, 0,   0,   71, 80,  71, 95,  64, 80,  64, 95,
    12, 0, 208, 255, 160, 255, 240, 254, 48,  0,   160, 255, 240, 254, 240, 255, 224, 255, 64,  254, 16,  0,   224, 255, 64,  254, 0,   0,   247, 240, 134, 250, 23, 107, 8,  107, 18, 84,  13, 84,
    12, 0, 176, 255, 48,  255, 0,   0,   80,  0,   48,  255, 0,   0,   208, 255, 160, 255, 240, 254, 48,  0,   160, 255, 240, 254, 0,   0,   32,  241, 27,  250, 31, 143, 0,  143, 24, 108, 7,  108,
    12, 0, 208, 255, 160, 255, 240, 254, 240, 255, 224, 255, 64,  254, 160, 255, 208, 255, 240, 254, 224, 255, 240, 255, 64,  254, 248, 245, 229, 244, 86,  250, 8,  107, 13, 84,  23, 107, 18, 84,
    12, 0, 48,  0,   160, 255, 240, 254, 96,  0,   208, 255, 240, 254, 16,  0,   224, 255, 64,  254, 32,  0,   240, 255, 64,  254, 8,   10,  229, 244, 86,  250, 55, 107, 40, 107, 50, 84,  45, 84,
    12, 0, 176, 255, 48,  255, 0,   0,   208, 255, 160, 255, 240, 254, 48,  255, 176, 255, 0,   0,   160, 255, 208, 255, 240, 254, 15,  246, 254, 244, 0,   250, 0,  143, 7,  108, 31, 143, 24, 108,
    12, 0, 80,  0,   48,  255, 0,   0,   208, 0,   176, 255, 0,   0,   48,  0,   160, 255, 240, 254, 96,  0,   208, 255, 240, 254, 171, 10,  129, 245, 88,  250, 63, 143, 32, 143, 56, 108, 39, 108,
    12, 0, 160, 255, 208, 255, 240, 254, 224, 255, 240, 255, 64,  254, 160, 255, 48,  0,   240, 254, 224, 255, 16,  0,   64,  254, 41,  241, 0,   0,   4,   250, 8,  107, 13, 84,  23, 107, 18, 84,
    12, 0, 96,  0,   208, 255, 240, 254, 96,  0,   48,  0,   240, 254, 32,  0,   240, 255, 64,  254, 32,  0,   16,  0,   64,  254, 215, 14,  0,   0,   4,   250, 23, 107, 8,  107, 18, 84,  13, 84,
    12, 0, 48,  255, 176, 255, 0,   0,   160, 255, 208, 255, 240, 254, 48,  255, 80,  0,   0,   0,   160, 255, 48,  0,   240, 254, 16,  241, 0,   0,   68,  250, 0,  143, 7,  108, 31, 143, 24, 108,
    12, 0, 208, 0,   176, 255, 0,   0,   208, 0,   80,  0,   0,   0,   96,  0,   208, 255, 240, 254, 96,  0,   48,  0,   240, 254, 240, 14,  0,   0,   68,  250, 31, 143, 0,  143, 24, 108, 7,  108,
    12, 0, 208, 255, 96,  0,   240, 254, 48,  0,   96,  0,   240, 254, 176, 255, 208, 0,   0,   0,   80,  0,   208, 0,   0,   0,   0,   0,   224, 14,  27,  250, 7,  108, 24, 108, 0,  143, 31, 143,
    12, 0, 96,  0,   48,  0,   240, 254, 208, 0,   80,  0,   0,   0,   48,  0,   96,  0,   240, 254, 80,  0,   208, 0,   0,   0,   171, 10,  127, 10,  88,  250, 24, 108, 31, 143, 7,  108, 0,  143,
    12, 0, 160, 255, 48,  0,   240, 254, 208, 255, 96,  0,   240, 254, 48,  255, 80,  0,   0,   0,   176, 255, 208, 0,   0,   0,   15,  246, 2,   11,  0,   250, 7,  108, 24, 108, 0,  143, 31, 143,
    12, 0, 240, 255, 32,  0,   64,  254, 16,  0,   32,  0,   64,  254, 208, 255, 96,  0,   240, 254, 48,  0,   96,  0,   240, 254, 0,   0,   9,   15,  134, 250, 13, 84,  18, 84,  8,  107, 23, 107,
    12, 0, 32,  0,   16,  0,   64,  254, 96,  0,   48,  0,   240, 254, 16,  0,   32,  0,   64,  254, 48,  0,   96,  0,   240, 254, 8,   10,  27,  11,  86,  250, 18, 84,  23, 107, 13, 84,  8,  107,
    12, 0, 224, 255, 16,  0,   64,  254, 240, 255, 32,  0,   64,  254, 160, 255, 48,  0,   240, 254, 208, 255, 96,  0,   240, 254, 248, 245, 27,  11,  86,  250, 13, 84,  18, 84,  8,  107, 23, 107};

u8 g_AreaDefTarget1[280] = {
    13, 0, 176, 255, 224, 255, 0,   0,   176, 255, 32,  0,   0,   0,   176, 255, 224, 255, 160, 255, 176, 255, 32,  0,   160, 255, 0, 16,  0, 0, 0, 0,   47, 167, 32, 167, 47, 150, 32, 150,
    13, 0, 80,  0,   224, 255, 0,   0,   80,  0,   32,  0,   0,   0,   80,  0,   224, 255, 160, 255, 80,  0,   32,  0,   160, 255, 0, 16,  0, 0, 0, 0,   47, 167, 32, 167, 47, 150, 32, 150,
    13, 0, 176, 255, 32,  0,   160, 255, 176, 255, 224, 255, 160, 255, 80,  0,   32,  0,   160, 255, 80,  0,   224, 255, 160, 255, 0, 0,   0, 0, 0, 16,  26, 144, 26, 155, 4,  144, 4,  155,
    13, 0, 144, 255, 32,  0,   160, 255, 144, 255, 224, 255, 160, 255, 176, 255, 32,  0,   160, 255, 176, 255, 224, 255, 160, 255, 0, 0,   0, 0, 0, 240, 31, 144, 31, 155, 26, 144, 26, 155,
    13, 0, 176, 255, 32,  0,   128, 255, 176, 255, 224, 255, 128, 255, 176, 255, 32,  0,   160, 255, 176, 255, 224, 255, 160, 255, 0, 240, 0, 0, 0, 0,   32, 144, 47, 144, 32, 150, 47, 150,
    13, 0, 112, 0,   32,  0,   160, 255, 80,  0,   32,  0,   160, 255, 112, 0,   224, 255, 160, 255, 80,  0,   224, 255, 160, 255, 0, 0,   0, 0, 0, 16,  0,  144, 4,  144, 0,  155, 4,  155,
    13, 0, 80,  0,   32,  0,   128, 255, 80,  0,   224, 255, 128, 255, 80,  0,   32,  0,   160, 255, 80,  0,   224, 255, 160, 255, 0, 240, 0, 0, 0, 0,   32, 144, 47, 144, 32, 150, 47, 150};

AreaDefRow g_AreaDefRows[2] = {{{20, 0, 1, 128}, g_AreaDefTarget0}, {{7, 1, 1, 0}, g_AreaDefTarget1}};

Callback g_AreaSteps[6] = {UI_MessageAnswerSetFromAnswerMessages, func_801F2C9C, Area_RefillWaterJugs, Area_AnswerPickRecordPair_801F2D70, func_801F2DC8, func_801F2E38};

AreaLoad g_AreaLoad = {
    g_AreaSetupStream, NULL, g_AreaDefRows,   NULL,         g_AreaScripts, g_AreaScripts14, &g_AreaScripts14[5], g_AreaCameraScripts, g_AreaExits, NULL, NULL, g_AreaUnk2C, 0, 0, 0, 0,
    g_AreaSteps,       NULL, &g_AreaSteps[5], func_801F31C0};

u8 D_801F39FC[40] = {9, 0, 10, 0, 11, 0, 12, 0, 13, 0, 14, 0, 15, 0, 16, 0, 17, 0, 14, 0, 24, 0, 35, 0, 255, 255, 0, 0, 8, 0, 1, 0, 4, 0, 5, 0, 7, 0, 9, 0};
