/* scena06: rhapala dock. */
#include "scena06_00.h"
#include "hooks/mods.h"

/* func_801F7C6C */
MATCH static void Scene_RunWyndiaCourt(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                HOOK_SCENE_SETUP_PARTY_OR_RECOVER(3, 4);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 4) {
                SYS_SetFlag(g_SceneFlags, 4);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 5:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_066, 6);
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0xF;
                switch (g_Game.members[0].facing) {
                    case FACING_UP_RIGHT:
                        HOOK_SCENE_SETUP_PARTY_OR_RECOVER(4, 0x14);
                        g_ScenarioState.sub_step = 11;
                        break;
                    case FACING_RIGHT:
                        HOOK_SCENE_SETUP_PARTY_OR_RECOVER(5, 0x14);
                        g_ScenarioState.sub_step = 11;
                        break;
                    case FACING_DOWN_RIGHT:
                        HOOK_SCENE_SETUP_PARTY_OR_RECOVER(6, 0x14);
                        g_ScenarioState.sub_step = 11;
                        break;
                }
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 0x14) {
                SYS_SetFlag(g_SceneFlags, 5);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 15:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0x19;
                HOOK_SCENE_SETUP_PARTY_OR_RECOVER(8, 0x1A);
                g_ScenarioState.sub_step = 16;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 0x1A) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 60;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                    g_ScenarioState.sub_step                                    = 17;
                    g_ScriptVars[1]                                             = g_ScratchPad.cells.bytes[0];
                }
            }
            break;
        case 17:
            if (SCENE_SPAWNED_FLAGS(g_ScriptVars[1]) == 0) {
                g_ScriptVars[0]          = 0x1B;
                g_ScriptVars[1]          = 0;
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x1C) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                    g_ScenarioState.sub_step                                    = 19;
                }
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x1E) {
                SYS_SetFlag(g_SceneFlags, 7);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801F8188 */
MATCH static void Scene_RunHoneyBalcony(void) {
    u8  slot;
    u8* char_slots;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_WYNDIA_HONEY_BALCONY, TO_COORD(113) + COORD_HALF, TO_COORD(9),
                                   AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 292;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = 0x700;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x5A;
                g_ScenarioState.sub_step                                    = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            SND_BGMPlay(0x27, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 5;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            break;
        case 5:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -949;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 7;
            }
            break;
        case 7:
            SND_SeqStop(0, 2);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 0xC) {
                break;
            }
            SND_BGMPlay(0x24, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            g_ScenarioState.sub_step = 9;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            break;
        case 9:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] != 0xE) {
                break;
            }
            g_ScenarioState.sub_step = 11;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 10);
            Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD(35), TO_COORD(41), AREA_ENTRY_MAP_LOADING);
            break;
        case 11:
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = 0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 2;
                g_ScenarioState.sub_step                                    = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x78;
                g_ScenarioState.sub_step                                    = 13;
            }
            break;
        case 13:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_ScenarioState.sub_step = 14;
            SYS_SetFlag(g_SceneFlags, 11);
            SYS_SetFlag(g_SceneFlags, 9);
            Item_VitalAdd(VITAL_ITEM_PASSPORT);
            break;
        case 14:
            if (g_ScriptVars[0] != 0x32) {
                break;
            }
            g_ScenarioState.sub_step = 15;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            /* FAKE: retail reads g_CharSlot as u8[]. */
            char_slots = (u8*)g_CharSlot;
            g_SaveData.characters[char_slots[CHAR_ID_PECO]].party_flags |= PARTY_FLAG_JOINED;
            g_SaveData.characters[char_slots[CHAR_ID_GARR]].party_flags |= PARTY_FLAG_JOINED;
            Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, TO_COORD(34), TO_COORD(42), FACING_RIGHT);
            break;
        case 15:
            Char_RebuildPartyStats();
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801F8B50 */
MATCH static void Scene_RunDockArrival(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_013, 1);
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                g_AreaScrollTargetX      = TO_COORD(53);
                g_AreaCameraSpeed        = 0x20;
                g_ScenarioState.sub_step = 3;
                g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            }
            break;
        case 3:
            if (g_AreaCameraMoving == 0) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0xA) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_026, 6);
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 7;
                SYS_SetFlag(g_SceneFlags, 13);
                Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(51), TO_COORD(33),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0xD) {
                SYS_SetFlag(g_SceneFlags, 15);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 10:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_041, 11);
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x15) {
                SYS_SetFlag(g_SceneFlags, 14);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 20:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_041, 21);
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 22;
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 1) {
                SYS_SetFlag(g_SceneFlags, 16);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 30:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_019, 31);
            break;
        case 31:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801F8F18 */
MATCH static void Scene_RunRhapalaCamp(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 2;
                Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD(18), TO_COORD(24),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x0C) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                g_ScenarioState.sub_step = 3;
                SYS_SetFlag(g_SceneFlags, 0x11);
                SND_SeqFadeOut(0, 0, 4, 0x1E);
            }
            break;
        case 3:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                SND_XAStartStream(0, 1);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (SND_XAIsIdle() != 0) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(46), FACING_RIGHT);
            }
            break;
        case 5:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* func_801F90C0 */
MATCH static void Scene_RunShisuDock(void) {
    u8 count;
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_ScenarioState.sub_step = 2;
            g_ScriptVars[2]          = 2;
            SYS_SetFlag(g_SceneFlags, 18);
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(46), TO_COORD(46),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_056, 3);
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -528;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 754;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                g_ScriptVars[0]                                             = 3;
                g_ScenarioState.sub_step                                    = 6;
            }
            break;
        case 6:
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ -= 0x40;
            count           = g_ScriptVars[3] + 1;
            g_ScriptVars[3] = count;
            if (count < 18) {
                break;
            }
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x13) {
                break;
            }
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 8;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 8:
            if (SCENE_SPAWNED_FLAGS(g_ScriptVars[3]) == 0) {
                g_ScriptVars[0]          = 0x14;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] != 0x16) {
                break;
            }
            g_ScenarioState.sub_step = 10;
            SYS_SetFlag(g_SceneFlags, 19);
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(44), TO_COORD(41),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_GamePrevSelection = 0x42;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 16);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 20:
            HOOK_SCENE_SETUP_PARTY_OR_RECOVER(6, 4);
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.sub_step = 22;
            g_AreaScrollTargetX      = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            break;
        case 22:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 5;
            g_ScenarioState.sub_step = 23;
            break;
        case 23:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            Party_AddZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 1000, SOURCE_EVENT), 0);
            g_ScriptVars[0]          = 8;
            g_ScenarioState.sub_step = 24;
            break;
        case 24:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 20);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 30:
            g_ScenarioState.sub_step = 31;
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(82), TO_COORD(51),
                                   AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_LEFT);
            break;
        case 31:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 32;
            break;
        case 32:
            if (g_ScriptVars[0] != 0x36) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E18[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FE3BC */
u8 g_PartySlotSelection[SCENA06_PARTY_SLOT_SELECTION_COUNT] ALIGNED(4) = {0x1C, 0x1C, 0x30, 0x1C,
                                                                          0x30, 0x28, 0x14, 0x00};
/* D_801FE3C4 */
ScenarioHandlers g_Scenario06Handlers ALIGNED(4)                       = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckRhapalaStep, Scene_CheckNever, Scene_CheckRhapalaCell,
};
/* D_801FE3D8 */
Callback g_SceneRhapalaModes[SCENA06_RHAPALA_MODES_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitRhapalaChapter, (Callback)Scene_ModeEnterArea, (Callback)Scene_ModeRun};

/* D_801FE3E4 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,       Scene_WyndiaCastleRun, Scene_RunWyndiaCourt,  Scene_RunHoneyBalcony, Scene_RunDockArrival,
    Scene_RunRhapalaCamp, Scene_RunShisuDock,    Scene_BeydTrainingRun, Scene_RunBeydSparring, Scene_RunZigDuel,
    Scene_RunBeydReward,  Scene_RunFlameChrysm,  Scene_RunMaekyssGorge, Scene_RunGenerator,    Scene_RunLighthouseBoss,
    Scene_RunBeaconLight, Scene_RunBeydGearLoot, Scene_RunCheckpoint};

/* D_801FE42C */
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot0);
SCENE_ACTOR_THUNK_0(Scene_WyndiaCastleBegin);
SCENE_ACTOR_THUNK_0(Scene_BeginWyndiaCourt);
SCENE_ACTOR_THUNK_0(Scene_BeginCourtWalk);
SCENE_ACTOR_THUNK_0(Scene_BeginCourtLook);
SCENE_ACTOR_THUNK_0(Scene_MarkDockVisited);
SCENE_ACTOR_THUNK_0(Scene_BeginDockArrival);
SCENE_ACTOR_THUNK_0(Scene_BeginDockWarn);
SCENE_ACTOR_THUNK_0(Scene_BeginShisuDock);
SCENE_ACTOR_THUNK_0(Scene_BeginDockPay);
SCENE_ACTOR_THUNK_0(Scene_BeginBeydReward);
SCENE_ACTOR_THUNK_0(Scene_BeginLighthouseTalk);
SCENE_ACTOR_THUNK_0(Scene_BeginWeaponLoot);
SCENE_ACTOR_THUNK_0(Scene_BeginArmorLoot);

SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot0),   SCENE_ACTOR_BIND(Scene_WyndiaCastleBegin),
    SCENE_ACTOR_BIND(Scene_BeginWyndiaCourt), SCENE_ACTOR_BIND(Scene_BeginCourtWalk),
    SCENE_ACTOR_BIND(Scene_BeginCourtLook),   SCENE_ACTOR_BIND(Scene_MarkDockVisited),
    SCENE_ACTOR_BIND(Scene_BeginDockArrival), SCENE_ACTOR_BIND(Scene_BeginDockWarn),
    SCENE_ACTOR_BIND(Scene_BeginShisuDock),   SCENE_ACTOR_BIND(Scene_BeginDockPay),
    SCENE_ACTOR_BIND(Scene_BeginBeydReward),  SCENE_ACTOR_BIND(Scene_BeginLighthouseTalk),
    SCENE_ACTOR_BIND(Scene_BeginWeaponLoot),  SCENE_ACTOR_BIND(Scene_BeginArmorLoot)};
/* D_801FE464 */
u8 g_SceneBeydStats[SCENA06_BEYD_STATS_COUNT] ALIGNED(4) = {0x32, 0x32, 0x1E, 0x18, 0x00, 0x0C, 0x00, 0x00};
/* D_801FE46C */
ActorMovementCallback g_SceneJumpCallbacks[SCENA06_JUMP_CALLBACKS_COUNT] ALIGNED(4) = {
    Scene_InitJumpMove, Scene_FlyJumpMove, Scene_LandJumpMove};
/* D_801FE478 */
u8 g_SceneRhapalaCells[SCENA06_RHAPALA_CELLS_COUNT] ALIGNED(4) = {0x4D, 0x5D, 0x34, 0x01, 0x02, 0x4D, 0x5E,
                                                                  0x34, 0x01, 0x02, 0x4D, 0x5D, 0x2E, 0x01,
                                                                  0x02, 0x4D, 0x74, 0x06, 0x01, 0x02};

SCENE_HOOK_THUNK_0(Scene_RhapalaHookIdle);

s8 (*g_SceneRhapalaHooks[SCENA06_RHAPALA_HOOKS_COUNT])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_CheckFlameChrysm,
    SCENE_HOOK_BIND(Scene_RhapalaHookIdle),
    (s8 (*)(void))(void (*)(void))Scene_TriggerGenerator,
    (s8 (*)(void))(void (*)(void))Scene_TriggerBeacon,
};

/* D_801FE49C */
PORT(const)
Callback g_Scenario06RunHandlers[SCENARIO_06_RUN_HANDLER_COUNT] = {
    Party_LoadRyuMomo, Party_LoadMomo, Party_LoadNinaYoung, Party_LoadNinaMomo,  Party_JoinMomo,
    Party_JoinPeco,    Scene_JoinNina, Party_LoadGarr,      Scene_JoinNinaSlot8, Party_LoadNinaGarr,
};

/* D_801FE4C4 */
PORT(const)
Callback g_Scenario06DispatchHandlers[SCENARIO_06_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRyuGarr, Scene_RemoveRyuMomo,  Scene_RemoveRyuPeco, Scene_RemoveGarr,
    Scene_RemovePeco,    Scene_RemovePecoGarr, Scene_RemoveMomo,    Scene_RemoveMomoPeco,
};
/* D_801FE4E4 */
u8 g_SceneSavedPartySize ALIGNED(4)                                                         = 0x00;
static u8                s_gap_801FE4E8[SCENE_RODATA_FILL_BYTES]                            = {0x00, 0x00, 0x00, 0x00};
/* D_801FE4EC */
u8                       g_SceneSavedBattleOrder[SCENE_SAVED_BATTLE_ORDER_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00,
                                                                                               0x00, 0x00, 0x00, 0x00};
