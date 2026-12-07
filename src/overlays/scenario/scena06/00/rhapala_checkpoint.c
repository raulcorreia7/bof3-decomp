/* scena06: rhapala checkpoint. */
#include "scena06_00.h"
#include "menu/save_data.h"

/* func_801FC498 */
MATCH void Scene_RunBeydGearLoot(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 0x1E;
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1: {
            u8* progress = g_ScriptVars;
            u8* stored;

            if (*progress != 0x1F) {
                break;
            }
            stored = &g_SaveData.characters[7].equip.weapon;
            if ((u8)Item_Add(ITEM_CATEGORY_WEAPON, *stored + 1, 1, 0) == 0) {
                *progress       = 0x20;
                g_ScriptVars[1] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            } else {
                strncpy((char*)g_TextVariables[0], (char*)Item_GetRecord(ITEM_CATEGORY_WEAPON, (u8)(*stored + 1)), ITEM_NAME_LENGTH);
                g_TextVariables[0][ITEM_NAME_LENGTH] = 0;
                MESSAGE_START_WAIT(MSG_SCENA06_148);
                SYS_SetFlag(g_SceneFlags, 0x22);
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        }
        case 10:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 0x23;
                g_ScenarioState.sub_step = 0xC;
            }
            break;
        case 12: {
            u8* progress = g_ScriptVars;
            u8* stored;

            if (*progress != 0x24) {
                break;
            }
            stored = &g_SaveData.characters[7].equip.armor;
            if ((u8)Item_Add(ITEM_CATEGORY_ARMOR, *stored + 1, 1, 0) == 0) {
                *progress       = 0x25;
                g_ScriptVars[1] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            } else {
                strncpy((char*)g_TextVariables[1], (char*)Item_GetRecord(ITEM_CATEGORY_ARMOR, (u8)(*stored + 1)), ITEM_NAME_LENGTH);
                g_TextVariables[1][ITEM_NAME_LENGTH] = 0;
                MESSAGE_START_WAIT(MSG_SCENA06_149);
                SYS_SetFlag(g_SceneFlags, 0x23);
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        }
        case 20:
            UI_MessageRequest(MSG_SYSTEM_NOTHING_FOUND);
            g_GameStateIndex         = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801FC718 */
MATCH void Scene_RunCheckpoint(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_RHAPALA_CHECKPOINT, 0xF8000, 0x2B0000, AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 3;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xF) {
                g_ScenarioState.sub_step = 4;
                g_GameFlags |= 8;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x14) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xF8;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                    g_ScenarioState.sub_step                                    = 5;
                }
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x18) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                    g_ScenarioState.sub_step                                    = 6;
                }
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x1B) {
                g_ScenarioState.sub_step = 7;
                Game_RequestAreaChange(AREA_ID_CHECKPOINT_BRIDGE, 0x2F0000, 0x530000, AREA_ENTRY_MAP_LOADING);
            }
            break;
        case 7:
            g_ScenarioState.sub_step = 8;
            g_GameFlags ^= 8;
            break;
        case 8:
            if (g_ScriptVars[0] == 9) {
                g_ScenarioState.sub_step = 10;
                SYS_SetFlag(g_SceneFlags, 0x3D);
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, 0x220000, 0x390000, FACING_UP);
            }
            break;
        case 9:
            break;
        case 10:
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

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the lead party member a field actor of type 6: claim a free slot and seed its row from the member. */
/* func_801FCB80 */
MATCH void Scene_SeedRhapalaActor(s32 script_id) {
    ACTOR_SEED_PARTY_SLOT(0, g_PartySlotSelection, 6, script_id + 112)
}
