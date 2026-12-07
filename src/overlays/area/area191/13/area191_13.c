/* area191: one source file; the bytes show no boundary inside this image. */
#include "area191_13.h"
#include "menu/save_data.h"

/* func_801F2C80 */
MATCH static void Area_DesertCampTintUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertCampTintModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2CC4 */
MATCH static void Area_DesertCampTintStart(void) {
    Actor* work;

    work                     = SELF(Actor);
    work->tint.bytes.rgb.b   = 0;
    work->tint.bytes.rgb.g   = 0;
    work->tint.bytes.rgb.r   = 0;
    SELF(Actor)->timer       = 60;
    SELF(Actor)->header.mode = 1;
}

/* func_801F2D00 */
MATCH static void Area_DesertCampTintBrighten(void) {
    u8 mode;

    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (mode & BYTE_MASK) {
        SELF(Actor)->tint.bytes.rgb.r += 1;
        SELF(Actor)->tint.bytes.rgb.g += 1;
        SELF(Actor)->tint.bytes.rgb.b += 1;
    } else {
        MESSAGE_START_WAIT(MSG_AREA191_RAKDA_SACRIFICE);
        SELF(Actor)->header.mode = 2;
    }
    Area_DrawScreenTint();
}

/* func_801F2DBC */
MATCH static void Area_DesertCampTintWaitMessage(void) {
    u8* state;

    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        state                    = &g_ScenarioState.sub_step;
        *state                   = *state + 1;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}

/* func_801F2E14 */
MATCH static void Area_DrawScreenTintOp(void) {
    Area_DrawScreenTint();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

MATCH void Area_DrawScreenTint(void) {
    Screen_DrawTintLayer(GFX_LAYER_SCENE_BACK, (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* func_801F2F18 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AnswerMessage.inc.c"

/* func_801F2F94 */
MATCH static void Area_AnswerPickRecordPair(void) {
    Actor* record;

    record = g_ScriptWorkRecord;
    MESSAGE_REQUEST_CLEAR();
    record->args[0] = D_801F41D0[g_UIMessageChoice * 2];
    /* FAKE: retail reloads the selection byte after the 0x18 store; the
     * compiler keeps the first load without a barrier (pure-C best 0x48/0x58). */
    FAKE_BARRIER();
    record->args[1] = D_801F41D1[g_UIMessageChoice * 2];
}

/* func_801F2FEC */
MATCH static void Area_AnswerSelectMessage_801F2FEC(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x6C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WorldMapSelectEventStep.inc.c"

/* func_801F3014 */
MATCH static void Area_RunSelectEventStep(void) {
    Area_WorldMapSelectEventStep();
}

/* func_801F3054 */
MATCH static void Area_AnswerBreakCamp(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        Scene_StartEvent(0x35, 0x1E);
    } else if (g_UIMessageChoice == 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0x14;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CloseTalk.inc.c"

static void func_801F3AB0(void);
static u16  Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode);
static void func_801F39AC(void);

MATCH static void func_801F3130(void) {
    Actor* work;

    Game_SetScriptActive();
    work = g_CurrentActor;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    work = g_CurrentActor;
    work->unk_7E++;
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0x19;
}

/* func_801F31A0 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F41D0 + 0xC, SELF(Actor)->vars[1]);
}

MATCH void func_801F31E4(void) {
    SELF(Actor)->scale_flag       = 2;
    SELF(Actor)->scale.x          = 65536;
    SELF(Actor)->scale.y          = 65536;
    SELF(Actor)->counter          = 0xFF;
    SELF(Actor)->voice_flags.raw  = 1;
    SELF(Actor)->tint.bytes.rgb.r = 0x50;
    SELF(Actor)->tint.bytes.rgb.g = 0x3C;
    SELF(Actor)->tint.bytes.rgb.b = 0;
    SELF(Actor)->vars[1]          = 1;
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F3278(void) {
    Actor* scratch;
    Actor* actor;
    Actor* check;
    u8     mode;
    s32    x;
    s32    step;
    s32    angle;
    s32    spin;

    scratch              = SELF(Actor);
    mode                 = scratch->counter - 1;
    x                    = scratch->pos.x.fixed;
    step                 = scratch->vel.x;
    angle                = scratch->scale.x;
    scratch->pos.x.fixed = x + step;
    spin                 = scratch->scale.y;
    scratch->scale.x     = angle + 0x2000;
    scratch->counter     = mode;
    check                = SELF(Actor);
    scratch->scale.y     = spin + 0x2000;

    if ((check->counter & 0x3) == 0) {
        check->vars[1] = 2;
    }

    /* FAKE: retail splits the last re-read across the copy so the row stays
     * in one register. */
    actor   = SELF(Actor);
    scratch = actor;
    if (scratch->counter == 0) {
        actor->vars[1] = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

MATCH static void func_801F3320(void) {
    Actor* scratch;
    Actor* actor;
    Actor* check;
    u8     mode;
    s32    x;
    s32    step;
    s32    angle;
    s32    spin;

    scratch              = SELF(Actor);
    mode                 = scratch->counter - 1;
    x                    = scratch->pos.x.fixed;
    step                 = scratch->vel.x;
    angle                = scratch->scale.x;
    scratch->pos.x.fixed = x + step;
    spin                 = scratch->scale.y;
    scratch->scale.x     = angle - 0x2000;
    scratch->counter     = mode;
    check                = SELF(Actor);
    scratch->scale.y     = spin - 0x2000;

    if ((check->counter & 0x3) == 0) {
        check->vars[1] = 1;
    }

    /* FAKE: retail splits the last re-read across the copy so the row stays
     * in one register. */
    actor   = SELF(Actor);
    scratch = actor;
    if (scratch->counter == 0) {
        actor->vars[1] = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F33C8 */
MATCH void Area_BreakCampEvent(void) {
    switch (g_SceneEventState.step) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA191_ASK_BREAK_CAMP);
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
                func_801F3AB0();
                SND_XAStartStream(0, 1);
                g_SceneEventState.step = 4;
            }
            break;
        case 4:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                u8* flag;
                FAKE_REG(u8, counter, "v0"); /* FAKE: retail keeps the counter in v0. */
                u8 flag_value;

                SYS_SetFlag(g_SceneEventFlags, 0x82);
                /* FAKE: statement boundary holds the step store above the counter loads. */
                do {
                    g_SceneEventState.step = 0xA;
                } while (0);
                counter    = D_80144F56;
                flag       = &g_ScenarioState.flags_01;
                D_80144F54 = 0;
                D_80146880 = 0;
                {
                    s32 write_value;

                    write_value = 0;
                    D_80146881  = write_value;
                    write_value = *flag;
                    flag_value  = write_value;
                }
                counter++;
                flag_value |= 1;
                D_80144F56 = counter;
                *flag      = flag_value;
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

/* func_801F3658 */
MATCH static u8 Area_DesertCampFirstStartEntryEvent35(s32 x, s32 y) {
    AREA_START_ENTRY_EVENT(0x35);
}

/* func_801F37AC */
MATCH u16 Area_CampTalkMessage(u8 character_id) {
    u8  area;
    u8  slot;
    u8  fatigue;
    u8  row;
    s32 base;

    /* kept: row is the found slot, then its table base, then the index; a local of its own for the slot changes the bytes. */
    for (row = 0; row < CAMP_MESSAGE_CHARACTER_COUNT; row++) {
        if (D_801F4248[row] == character_id) {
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
            row = row + D_801F4250[area];
        }
    } else {
        row = base + CAMP_MESSAGE_AREA_LAST;
    }
    if (SYS_TestFlag(g_SceneFlags, 2) != 0) {
        return D_801F4218[row];
    }
    return D_801F41E8[row];
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_IndexedEntry.inc.c"

/* func_801F3924 */
MATCH static u16 Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode) {
    AREA_INDEXED_ENTRY(D_801F4290, D_801F4260);
}

/* func_801F3964 */
MATCH static void Area_CampInit(void) {
    if (g_ScenarioState.scenario_id == 0xE) {
        if (SYS_TestFlag(g_SceneFlags, 5)) {
            return;
        }
    }
    func_801F39AC();
}

MATCH static void func_801F39AC(void) {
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
            Actor_SpawnFromRecord(D_801F43D8[mode] + i * 17);
        }
    }
}

MATCH static void func_801F3AB0(void) {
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
    do {
        if (g_Characters[count].party_flags & 0x1) {
            g_Characters[count].status = 0;
            g_Characters[count].hp     = g_Characters[count].stats.max_hp;
            g_Characters[count].ap     = g_Characters[count].stats.max_ap;
        }
        count += 1;
    } while (count < CHAR_INDEX_COUNT);

    /* kept: the byte loads unsigned; the signed `> 0` test becomes `blez`. */
    count = 0;
    if ((s16)g_Game.party_size > 0) {
        src_base  = g_Characters;
        dest_base = D_80145F04;
        dest_off  = 0;
        do {
            /* kept: D_80145F04 is g_Game.members[0].chr; the member form and the offset-first sum change the bytes. */
            *MEM_PTR(Character, dest_off + (u32)dest_base) = src_base[g_CharSlot[g_PartyFieldOrder[count]]];
            dest_off += BATTLE_PARTY_STRIDE;
            count += 1;
        } while (count < g_PartySize); /* kept: g_Game.party_size here adds a load. */
    }
}

MATCH void func_801F3BE0(void) {
    /* FAKE: Retail keeps the scene-flag address in v0; no pure-C shape moves
     * it off a0 without the pin (best draft 96.93%, work/.../801F3BE0). */
    FAKE_REG(u8*, flag, "v0");
    u8 counter;

    flag = g_SceneEventFlags;
    if (SYS_TestFlag(flag, 119)) {
        /* FAKE: Retail keeps the scene flag byte in a0 through the delay slot. */
        FAKE_REG(u8, flag_value, "a0");

        counter    = D_80144F56;
        flag       = &g_ScenarioState.flags_01;
        D_80144F54 = 0;
        D_80146880 = 0;
        D_80146881 = 0;
        flag_value = *flag;
        counter    = counter + 1;
        flag_value |= 1;
        D_80144F56 = counter;
        *flag      = flag_value;
        Actor_Clear();
    }
}
