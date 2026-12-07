/* area192: one source file; the bytes show no boundary inside this image. */
#include "area192_13.h"
#include "menu/save_data.h"

/* func_801F2C80 */
#include "overlays/area/shared/Area_AnswerMessage.inc.c"

/* func_801F2CFC */
MATCH static void Area_AnswerPickRecordPair_801F2CFC(void) {
    Actor* record;

    record = g_ScriptWorkRecord;
    MESSAGE_REQUEST_CLEAR();
    record->args[0] = D_801F380C[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection byte after the 0x18 store; the
     * compiler keeps the first load without a barrier (pure-C best 0x48/0x58). */
    FAKE_BARRIER();
    record->args[1] = D_801F380D[g_UIMessageChoice * 2];
}

/* func_801F2D54 */
MATCH static void Area_AnswerSelectMessage_801F2D54(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x6C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WorldMapSelectEventStep.inc.c"

/* func_801F2D7C */
MATCH static void Area_RunSelectEventStep(void) {
    Area_WorldMapSelectEventStep();
}

MATCH static void func_801F2DBC(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        Scene_StartEvent(0x36, 0x1E);
    } else if (g_UIMessageChoice == 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0x14;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CloseTalk.inc.c"

static void func_801F3548(void);
static u16  Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode);
static void func_801F3444(void);

MATCH void func_801F2E98(void) {
    switch (g_SceneEventState.step) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA192_ASK_BREAK_CAMP);
            g_SceneEventState.step = 1;
            break;
        case 2:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_SceneEventState.step = 3;
            }
            break;
        case 3:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SND_BGMPause(g_SndBGMId);
                func_801F3548();
                SND_XAStartStream(0, 1);
                g_SceneEventState.step = 4;
            }
            break;
        case 4:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                u8* flag;
                u8  flag_value;

                SYS_SetFlag(g_SceneEventFlags, 0x82);
                g_SaveData.desert.clock = 0x1E0;
                flag                    = &g_ScenarioState.flags_01;
                D_80146880              = 0;
                {
                    s32 write_value;

                    write_value = 0;
                    D_80146881  = write_value;
                    write_value = *flag;
                    flag_value  = write_value;
                }
                g_SceneEventState.step = 0xA;
                flag_value &= ~1;
                *flag = flag_value;
            }
            break;
        case 10:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                u16* area;

                Game_ClearScriptActive();
                area = &g_SaveData.return_point.area_id;
                Game_RequestAreaChange(*area, g_SaveData.return_point.x, g_SaveData.return_point.y, FACING_DOWN_RIGHT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.return_point.pending = 0;
                /* The scene-event flag block sits 0x120 bytes before the saved area id. */
                SYS_ClearFlag((u8*)area - 0x120, 0x77);
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 20:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
        case 30:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                s8* word;
                u8* flag;
                u8  value;

                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(24), TO_COORD(48), FACING_UP);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                word  = &g_SaveData.return_point.pending;
                *word = 0;
                /* The scene-event flag block sits 0x122 bytes before the saved area byte. */
                SYS_ClearFlag((u8*)word - 0x122, 0x77);
                flag                   = &g_ScenarioState.flags_01;
                value                  = *flag;
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
                value &= ~1;
                *flag = value;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryEvent.inc.c"

/* func_801F3118 */
MATCH static u8 Area_DesertCampSecondStartEntryEvent36(s32 x, s32 y) {
    AREA_START_ENTRY_EVENT(0x36);
}

MATCH u16 func_801F326C(u8 character_id) {
    u8  area;
    u8  slot;
    u8  fatigue;
    u8  row;
    s32 base;

    /* kept: row is the found slot, then its table base, then the index; a local of its own for the slot changes the bytes. */
    for (row = 0; row < CAMP_MESSAGE_CHARACTER_COUNT; row++) {
        if (D_801F3878[row] == character_id) {
            break;
        }
    }
    area = g_SaveData.desert.days;
    base = row * CAMP_MESSAGE_ROW_SIZE;
    row  = base;
    if (area >= CAMP_MESSAGE_ROW_SIZE) {
        area = CAMP_MESSAGE_AREA_LAST;
    }
    slot    = g_CharSlot[character_id];
    fatigue = g_Characters[slot].fatigue;
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 0xA) != 0) {
        return Area_SelectIndexedEntry(row, character_id, area, fatigue);
    }
    if (fatigue < 8) {
        if (fatigue >= 5 && area < 7) {
            row = base + 7;
        } else {
            row = row + D_801F3880[area];
        }
    } else {
        row = base + CAMP_MESSAGE_AREA_LAST;
    }
    if (SYS_TestFlag(g_SceneFlags, 2) != 0) {
        return D_801F3848[row];
    }
    return D_801F3818[row];
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_IndexedEntry.inc.c"

/* func_801F33E4 */
MATCH static u16 Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode) {
    AREA_INDEXED_ENTRY(D_801F38C0, D_801F3890);
}

MATCH static void func_801F3424(void) {
    func_801F3444();
}

MATCH static void func_801F3444(void) {
    u8* flags;
    u8  fatigue;
    u8  mode;
    u8  i;
    s16 slot;

    /* The flag rows lie in the save block above the record; retail reaches them from its base. */
    flags   = &g_Characters[0].fatigue;
    fatigue = flags[0];
    if (SYS_TestFlag(flags + 0x5A6, 0x77) != 0) {
        return;
    }
    if (!SYS_TestFlag(flags + 0x576, 0xA)) {
        if (fatigue < CHARACTER_FATIGUE_MAX) {
            if (fatigue < 5) {
                mode = g_SaveData.desert.days >= 5;
            } else {
                mode = 1;
            }
        } else {
            mode = 2;
        }
    } else if (fatigue < 5) {
        mode = g_SaveData.desert.days >= 5;
    } else {
        mode = 2;
    }
    for (i = 0; i < 6; i++) {
        slot                         = Actor_FindFreeField();
        g_ScratchPad.cells.halves[0] = slot;
        if (slot != GAME_NONE) {
            Actor_SpawnFromRecord(D_801F3A08[mode] + i * 17);
        }
    }
}

MATCH static void func_801F3548(void) {
    Character* record;
    s32        count;
    s32        dest_off;
    Character* src_base;
    u8*        dest_base;
    /* FAKE: address-taken 8-byte local reserves retail's unused frame slot;
     * the pointer itself is never dereferenced. */
    u8         buffer[8];
    u8*        buffer_ptr;

    buffer_ptr = buffer;
    count      = 0;
    record     = g_Characters;
    do {
        if (g_Characters[count].party_flags & 0x1) {
            g_Characters[count].status = 0;
            g_Characters[count].hp     = g_Characters[count].stats.max_hp;
            g_Characters[count].ap     = g_Characters[count].stats.max_ap;
        }
        record += 1;
        count += 1;
    } while (count < CHAR_INDEX_COUNT);

    /* Signed gate: retail tests the party byte with blez. */
    count = 0;
    if ((s16)g_Game.party_size > 0) {
        src_base  = g_Characters;
        dest_base = D_80145F04;
        dest_off  = 0;
        do {
            /* Destination offset-first addition keeps retail's addu operand order. */
            *MEM_PTR(Character, dest_off + (u32)dest_base) = src_base[g_CharSlot[g_PartyFieldOrder[count]]];
            dest_off += BATTLE_PARTY_STRIDE;
            count += 1;
        } while (count < g_PartySize);
    }
}

MATCH void func_801F3678(void) {
    u8* flag;

    if (SYS_TestFlag(g_SceneEventFlags, 119)) {
        flag                    = &g_ScenarioState.flags_01;
        g_SaveData.desert.clock = 0x1E0;
        D_80146880              = 0;
        D_80146881              = 0;
        *flag                   = *flag & 0xFE;
        Actor_Clear();
    }
}
