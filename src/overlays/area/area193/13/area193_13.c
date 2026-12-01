/* area193: one source file; the bytes show no boundary inside this image. */
#include "area193_13.h"
#include "menu/save_data.h"

/* func_801F2C70 */
MATCH static void UI_MessageAnswerSet(void) {
    g_UIMessageRequest = g_AreaAnswerMessages[g_UIMessageChoice];
}

MATCH s32 func_801F2C9C(void) {
    g_UIMessageRequest = D_801F3A08[g_UIMessageChoice];
    if (g_UIMessageChoice == 1) {
        Game_SetScriptActive();
        g_ScenarioState.state_04 = 1;
        g_ScenarioState.step     = 0;
    }
}

/* func_801F2CFC */
MATCH static void Area_RefillWaterJugs(void) {
    g_UIMessageRequest = D_801F3A10[g_UIMessageChoice];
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
    record->vars[0] = D_801F3A18[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection byte after the 0x18 store; the
     * compiler keeps the first load without a barrier (pure-C best 0x48/0x58). */
    FAKE_BARRIER();
    record->vars[1] = D_801F3A19[g_UIMessageChoice * 2];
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

    selection          = g_UIMessageChoice;
    table              = *(struct MessageSelections*)D_801F2C04;
    g_UIMessageRequest = table.pair[selection].first;
    /* FAKE: Retail stores the first field before it loads the second. */
    FAKE_BARRIER();
    g_SceneEventState.step = table.pair[selection].second;
}

MATCH static void func_801F2E38(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        Game_SetScriptActive();
        g_CurrentActor->unk_7E += 1;
    }
}

MATCH void func_801F2EA0(void) {
    switch (g_SceneEventState.step) {
        case 0:
            break;
        case 10:
            MESSAGE_START_WAIT(MSG_AREA193_ASK_LEAVE_DESERT);
            g_SceneEventState.step = 0xB;
            break;
        case 12:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                u8* flag;

                SYS_ClearFlag(g_SceneEventFlags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1200), TO_COORD(0x17FF), FACING_UP_RIGHT);
                g_SaveData.return_point.facing = FACING_UP_RIGHT;
                g_SaveData.desert.reserve      = 0xF0;
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.desert.clock = 0;
                g_SaveData.desert.days  = 0;
                D_80146880              = 0;
                D_80146881              = 0;
                g_SceneEventState.mode  = SCENE_EVENT_NONE;
                g_SceneEventState.step  = 0;
                flag                    = &g_ScenarioState.flags_01;
                *flag |= 1;
            }
            break;
        case 14:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                SYS_ClearFlag(g_SceneEventFlags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_WORLD_MAP, TO_COORD(0x16), TO_COORD(0x15), FACING_RIGHT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 16:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 20:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                MESSAGE_START_WAIT(SYS_TestFlag(&g_Scenario2Flags[0x60], 3) ? 0x25 : 0x20);
                g_SceneEventState.step = 0x15;
            }
            break;
        case 21:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                SND_XAStartStream(0, 1);
                g_SceneEventState.step = 0x16;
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
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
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
    if (SYS_TestFlag(g_SceneEventFlags, 138)) {
        g_SceneEventState.mode = 0x39;
        g_AreaDrawFlags        = 0;
        g_SceneEventState.step = 0x14;
    } else {
        g_GameRequestType = UI_MODE_FADE_IN;
    }
}
