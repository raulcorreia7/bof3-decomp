/* The port tabs and the party swap menu, with the skill ink steps. */
#include "shop_00.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "area/map.h"

#include "overlays/menu/shared/SAVE_DrawPortTabs.h"

/* func_801DE188 */
MATCH void Menu_RunPartySwap(void) {
    SYS_DISPATCH_BYTE(g_PartySwapStepRoutines, g_MenuStep.sub_step);
}

/* func_801DE1C4 */
MATCH void Menu_RunPartySwapOpen(void) {
    SYS_DISPATCH_BYTE(g_PartySwapOpenStepRoutines, g_MenuStep.state);
}

/* func_801DE200 */
MATCH void Menu_PartySwapOpenInit(void) {
    /* FAKE: retail reserves 0x18 frame bytes no statement touches (only ra at 0x28 is accessed); no struct, array or argument explains them. */
    FAKE_STACK_PADS(u8, 24);
    s32 party_count;
    s32 search_limit;
    s32 count;
    s32 flag_index;
    s32 standby_index;
    s32 record_offset;
    /* FAKE: retail homes the inner search index in $v1; gcc 2.7.2 assigns the opposite pair without a pin. */
    FAKE_REG(s32, order_index, "v1");
    /* FAKE: retail homes the flag counter in $v1; the flag loop and the standby loop share that home. */
    FAKE_REG(s32, marked, "v1");
    s32 clear_index;
    /* FAKE: retail homes the standby counter in $v1; gcc 2.7.2 assigns the pair swapped. */
    FAKE_REG(s32, standby_count, "v1");
    u8* record;
    u8  standby_total;
    s32 limit;
    u8  flag_value;
    u8  standby_value;
    s32 total;

    /* The retail copies the whole $v0 (move t1,v0); shop_00.h declares Party_CountOrder as u8(u8), so the call is made through a word-typed pointer. */
    count         = ((s32 (*)(u8))Party_CountOrder)(0);
    search_limit  = count & BYTE_MASK;
    record        = &g_Characters[0].character_id;
    record_offset = 0;
    D_801E6250    = 0;
    do {
        order_index = 0;
        if (((u8*)&g_Characters[0].party_flags)[record_offset] & 0x1) {
            limit = search_limit;
            if (search_limit != 0) {
            loop_4:
                if (*record != g_PartyFieldOrder[order_index]) {
                    order_index += 1;
                    if (order_index < limit) {
                        goto loop_4; /* retail branch */
                    }
                }
            }
            if (order_index == search_limit) {
                standby_total                         = D_801E6250;
                D_801E6250                            = standby_total + 1;
                D_801E6244[standby_total & BYTE_MASK] = *record;
            }
        }
        record += PARTY_RECORD_STRIDE;
        record_offset += PARTY_RECORD_STRIDE;
    } while ((s32)record < (s32)&g_Characters[CHAR_INDEX_COUNT].character_id);
    party_count = count & BYTE_MASK;
    marked      = 0;
    if (party_count > 0) {
        flag_value = 1;
        flag_index = 0;
        do {
            D_801E6248[flag_index] = flag_value;
            marked += 1;
            flag_index += 2;
        } while (marked < party_count);
    }
    if (marked < 3) {
        clear_index = marked * 2;
        do {
            D_801E6248[clear_index] = 0;
            clear_index += 2;
        } while (clear_index < 6);
    }
    standby_count = 0;
    total         = D_801E6250;
    if (total > 0) {
        standby_value = 1;
        standby_index = 0;
        do {
            D_801E6249[standby_index] = standby_value;
            standby_index += 2;
        } while (++standby_count < D_801E6250);
    }
    D_8014865A = 0x7F;
    D_8014865D = 0x7F;
    D_801E6254 = 0xFF;
    D_80148658 = 0;
    D_80148659 = 0;
    D_80148654 = 3;
    D_80148652 += 1;
    UI_ModeSet(2U);
}

/* File-local declaration. */

/* func_801DE3C8 */
MATCH void Menu_StartFadeIn(void) {
    volatile u8* counter;
    u8           count;

    if (WINDOW_EFFECT_IDLE()) {
        UI_ModeSet(UI_MODE_FAST_FADE_IN);
        counter  = &g_MenuStep.state;
        count    = *counter;
        *counter = count + 1;
    }
}

/* func_801DE40C */
MATCH void Menu_PartySwapOpenWait(void) {
    u8* counter;
    u8  count;

    func_801DF6A8();
    if (WINDOW_EFFECT_IDLE()) {
        counter          = &g_MenuStep.sub_step;
        count            = *counter;
        g_MenuStep.state = 0;
        *counter         = count + 2;
    }
}

/* func_801DE45C */
MATCH void Menu_PartySwapSlideIn(void) {
    u8* timer;
    u8  count;

    Menu_DrawClutStrip(g_WindowClut);
    func_801DEE64();
    timer = &D_80148654;
    if (TIMER_EXPIRED(*timer)) {
        count      = D_80148651;
        *timer     = 3;
        D_80148651 = count + 1;
    }
}

/* func_801DE4C8 */
MATCH void Menu_PickPartyMember(void) {
    u8  prev_index;
    u8  prev_side;
    u8* side;
    s32 buttons;
    u8  count;
    u8  result;

    func_801DF6A8();
    if (D_801E6254 == GAME_NONE) {
        UI_TextDraw(26, 20, 0, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_AREA175_PICK_ITEM));
    } else {
        UI_MessageSetVariable(0, 5, g_Characters[MEM_PTR(u8, g_CharSlot)[D_801E6254]].name);
        UI_TextDraw(26, 20, 0, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_AREA175_CONFIRM_ITEM));
    }
    buttons    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    count      = Party_CountOrder(PARTY_ORDER_FIELD);
    side       = (u8*)&D_80148658;
    prev_side  = *side;
    prev_index = D_80148659;
    if ((buttons & (PADLright | PADLleft)) && D_801E6250 != 0) {
        *side ^= 1;
    }
    if (D_80148658 == 0) {
        if (count - 1 < D_80148659) {
            D_80148659 = count - 1;
        }
    } else {
        if (D_801E6250 - 1 < D_80148659) {
            D_80148659 = D_801E6250 - 1;
        }
    }
    if (buttons & PADLup) {
        u8* index;

        index = (u8*)&D_80148659;
        if ((s8)(*index -= 1) < 0) {
            *index = (D_80148658 == 0) ? count - 1 : D_801E6250 - 1;
        }
    } else if (buttons & PADLdown) {
        u8* index;
        s32 value;

        index = (u8*)&D_80148659;
        value = (s8)(*index += 1);
        if (D_80148658 == 0) {
            if (count - 1 < value) {
                goto wrap_index;
            }
        } else if (D_801E6250 - 1 < value) {
            goto wrap_index;
        }
        /* The jump keeps the two compare arms apart; gcc merges them into one otherwise. */
        goto index_kept;
    wrap_index:
        D_80148659 = 0;
    index_kept:;
    }
    if (prev_side != D_80148658 || prev_index != D_80148659) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        s8* cursor;
        u8  chosen_side;
        u8  chosen_index;

        cursor = &D_8014865A;
        if (*cursor == 0x7F) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            chosen_side  = D_80148658;
            chosen_index = D_80148659;
            *cursor      = chosen_side;
            D_8014865D   = chosen_index;
            return;
        }
        result     = func_801DF478();
        D_801E6254 = result;
        SND_SEPlay(result == GAME_NONE ? EMI_SE_ID(SND_BANK_COMMON, 3) : EMI_SE_ID(SND_BANK_COMMON, 7));
        D_8014865A = 0x7F;
        D_8014865D = 0x7F;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        s8* cursor;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        cursor = &D_8014865A;
        if (*cursor != 0x7F) {
            *cursor    = 0x7F;
            D_8014865D = 0x7F;
            return;
        }
        g_MenuStep.state = 0;
        g_MenuStep.sub_step += 1;
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
    }
}

/* func_801DE850 */
MATCH void Menu_RunPartySwapReplace(void) {
    SYS_DISPATCH_BYTE(g_PartySwapReplaceStepRoutines, g_MenuStep.state);
}

/* func_801DE88C */
MATCH void Menu_PartySwapReplaceOpen(void) {
    u8 count;

    if (WINDOW_EFFECT_IDLE()) {
        func_801DF90C();
        count      = D_80148652;
        D_80148654 = 2;
        D_80148652 = count + 1;
    } else {
        func_801DF6A8();
    }
}

/* func_801DE8E8 */
MATCH void Menu_PartySwapReplaceWait(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    volatile u8* timer = &D_80148654;
    u8           count;

    func_801DF90C();
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        D_80148652 += 1;
    }
}

/* Refreshes the status-panel rows and the field-camera scroll. */
/* func_801DE944 */
MATCH void Menu_PartySwapReplaceChoose(void) {
    u8*  party;
    u8*  actor;
    u8   mode;
    s32  i;
    u8*  step;
    s32  row;
    s32* scroll;
    s32  scroll_x;
    s32  scroll_y;
    s32  count;
    /* FAKE: the member reads need no spill slots; retail reserves 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    func_801DF90C();
    party = g_SaveData.party.order[0];
    actor = &g_Game.members[0].chr.character_id;
    mode  = actor[0];
    EMI_PartyLoadArchives(party[0], g_PartyFieldOrder[1], g_PartyFieldOrder[2], 0);
    if (g_SaveData.return_point.pending == 0 || (SYS_TestFlag(g_SaveData.scene_event_flags, 119) != 0 && g_GameAreaId != AREA_ID_ADULT_CAMP) || g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        i = 0;
        if (i < g_Game.party_size) {
            row = 0;
            do {
                SELF_SET(((u8*)g_Game.members + row));
                Party_MemberLoadSprite(((PartyMember*)((u8*)&g_Game.members[0] + row))->chr.character_id, (u8)i);
                Script_Select(SELF(Actor)->direction);
                if (g_SaveData.return_point.pending != 0) {
                    ACTOR_SET_MODE(0);
                    SELF(Actor)->header.step = 0;
                    SELF(Actor)->unk_03      = 0;
                    SELF(Actor)->unk_04      = 0;
                }
                row += BATTLE_PARTY_STRIDE;
                i++;
            } while (i < g_PartySize);
        }
        if (mode != CHAR_ID_GARR && g_Game.members[0].chr.character_id == CHAR_ID_GARR) {
            g_Game.members[0].pos.x.fixed += g_ShopFacingSteps[g_Game.members[0].facing].vx << 15;
            g_Game.members[0].pos.y.fixed += g_ShopFacingSteps[g_Game.members[0].facing].vy << 15;
        }
        if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            Area_InitMapRenderer();
        }
    } else {
        SELF_SET((actor - 0x79));
        g_Game.party_size        = 1;
        g_Game.members[0].slot   = 0;
        *(Character*)(actor - 5) = g_SaveData.characters[0];
        SELF(Actor)->unk_48      = 0;
        Party_MemberLoadSprite(g_Game.members[0].chr.character_id, 0);
        Script_Select(SELF(Actor)->direction);
        ACTOR_SET_MODE(0);
        SELF(Actor)->header.step = 0;
        SELF(Actor)->unk_03      = 0;
        SELF(Actor)->unk_04      = 0;
    }
    if (g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        i = 0;
        if (i < g_PartySize) {
            count = g_PartySize;
            for (; i < count; i++) {
                g_Game.members[i].pos.x.fixed = g_ShopBoatPartyPositions[i].vx;
                g_Game.members[i].pos.y.fixed = g_ShopBoatPartyPositions[i].vy;
                g_Game.members[i].pos.z.fixed = g_ShopBoatPartyPositions[i].vz;
            }
        }
        if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            Area_InitMapRenderer();
        }
    }
    if (g_GameAreaId == AREA_ID_BEYD_TRAINING) {
        if ((i = 0) < g_Game.party_size) {
            scroll_x = TO_COORD(25);
            scroll_y = TO_COORD(60);
            scroll   = &D_80145EC4;
            do {
                g_Game.members[i].pos.x.fixed = scroll_x;
                g_Game.members[i].pos.y.fixed = scroll_y;
                g_Game.members[i].pos.z.fixed = TO_COORD(Area_HeightSample(scroll[0], scroll[1]));
                i++;
            } while (i < g_Game.party_size);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        Area_InitMapRenderer();
    }
    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    step = &g_MenuStep.state;
    (*step)++;
}

/* func_801DEE20 */
MATCH void Menu_PartySwapReplaceEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        D_80148654          = 0;
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
        D_8014865F          = 1;
    }
}

MATCH void func_801DEE64(void) {
    u8  count;
    u8  slot;
    u8  id;
    s32 row_y;
    u8* counter;
    u8* counter_end;

    count = Party_CountOrder(PARTY_ORDER_FIELD);
    for (slot = 0; slot < count; slot++) {
        counter = &D_80148654;
        row_y   = slot * 0x36;
        id      = g_CharSlot[g_PartyFieldOrder[slot]];
        Menu_DrawCharacterWindow((0x11 - (*counter * 0x28)) & HALF_MASK, (row_y + 0x3E) & 0xFFFE, id, g_Characters[id].party_flags & 0x2, 0);
        TEXT_Format(g_UITextFormatBuffer, D_801D0E60, slot + 1);
        row_y += 0x43;
        UI_TextDrawGlyphString(26 - (*counter * 40), row_y, 0U, g_UITextFormatBuffer);
    }
    /* FAKE: second pointer local for the post-loop use, pure-C best 85.85%. */
    counter_end = &D_80148654;
    func_801DF00C(((*counter_end * 0x2D) + 0x96) & HALF_MASK, 0x3B);
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - (*counter_end * 8)) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
}

#ifdef NON_MATCHING
NON_MATCHING void func_801DF00C(s32 x, s32 y) {
    Character* record;
    s16        base_x;
    s16        base_y;
    u8         row;
    u8         highlight;
    u32        clut;
    u32        index;

    Menu_DrawWindowFrame(x, y, 0x12, 0x15);
    base_x    = x + 7;
    base_y    = y + 6;
    highlight = 0;
    for (row = 0; row < D_801E6250; row++) {
        clut   = 0;
        record = &g_Characters[g_CharSlot[D_801E6244[row]]];
        UI_WindowDraw(base_x, base_y, MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT, UI_WINDOW_OPEN_TOP_LEFT, g_WindowStyle);
        Menu_DrawCharacterPortrait(x + 0x5D, base_y, record->character_id, highlight ? 1 : (record->status >> 6) & 2);
        index = clut & BYTE_MASK;
        UI_TextDraw(base_x + 20, base_y + 1, index, CHARACTER_NAME_LENGTH, record);
        Menu_DrawIcon(base_x + 2, base_y + 0x15, 3, D_801D0E78[0]);
        TEXT_Format(g_UITextFormatBuffer, D_801D0E64, record->level);
        UI_TextDrawGlyphString(x + 0x1F, base_y + 0x15, index, g_UITextFormatBuffer);
        if ((LOWU(record->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
            if (g_FrameCount & 0x20) {
                UI_TextDrawString(base_x + 0x30, base_y + 0x15, index != 0 ? index : 1, MENU_LABEL_LENGTH, D_801E5C68);
            } else {
                UI_TextDrawString(base_x + 0x30, base_y + 0x15, index != 0 ? index : 1, MENU_LABEL_LENGTH, D_801E5C70);
            }
        } else if (record->status & STATUS_POISONED) {
            UI_TextDrawString(base_x + 0x30, base_y + 0x15, index != 0 ? index : 1, MENU_LABEL_LENGTH, D_801E5C68);
        } else if (record->status & STATUS_CONFUSED) {
            UI_TextDrawString(base_x + 0x30, base_y + 0x15, index != 0 ? index : 1, MENU_LABEL_LENGTH, D_801E5C70);
        }
        Menu_DrawIcon(base_x + 2, base_y + 0x1D, 0, 0);
        if (!highlight) {
            if (record->status & STATUS_LOW_HP)
                clut = 4;
            if (record->hp < 2)
                clut = 2;
        } else {
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, D_801D0E68, record->hp);
        UI_TextDrawGlyphString(x + 0x1F, base_y + 0x1D, clut, g_UITextFormatBuffer);
        clut = highlight ? 7 : (record->fatigue != 0) * 4;
        TEXT_Format(g_UITextFormatBuffer, D_801D0E70, record->stats.max_hp);
        UI_TextDrawGlyphString(x + 0x1F, base_y + 0x1D, clut, g_UITextFormatBuffer);
        Menu_DrawIcon(base_x + 2, base_y + 0x25, 1, 0);
        clut = highlight ? 7 : 0;
        if (!highlight) {
            if ((record->stats.max_ap >> 2) >= record->ap)
                clut = 4;
            if (record->ap == 0)
                clut = 2;
        } else {
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, D_801D0E68, record->ap);
        UI_TextDrawGlyphString(x + 0x1F, base_y + 0x25, clut, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, D_801D0E70, record->stats.max_ap);
        UI_TextDrawGlyphString(x + 0x1F, base_y + 0x25, 0, g_UITextFormatBuffer);
        base_y += 0x34;
    }
}
#else
INCLUDE_ASM(func_801DF00C);
#endif

MATCH void Menu_SwapBytes_801DF464(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

MATCH s32 func_801DF478(void) {
    u8  field_id;
    u8  standby_id;
    u8  slot;
    s32 record_offset;

    if (D_80148658 == D_8014865A) {
        if (D_80148658 == 0) {
            Menu_SwapBytes_801DF464(&g_PartyFieldOrder[D_80148659], &g_PartyFieldOrder[(s8)D_8014865D]);
        } else {
            Menu_SwapBytes_801DF464(&D_801E6244[D_80148659], &D_801E6244[(s8)D_8014865D]);
        }
        return 0xFF;
    }
    if (D_80148658 == 0) {
        field_id   = g_PartyFieldOrder[D_80148659];
        standby_id = D_801E6244[(s8)D_8014865D];
    } else {
        field_id   = g_PartyFieldOrder[(s8)D_8014865D];
        standby_id = D_801E6244[D_80148659];
    }
    record_offset = g_CharSlot[field_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_Characters[0].party_flags)[record_offset] & 0x2) {
        return field_id;
    }
    record_offset = g_CharSlot[standby_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_Characters[0].party_flags)[record_offset] & 0x2) {
        return standby_id;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    for (slot = 0; slot < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); slot++) {
        if (g_PartyFieldOrder[slot] == field_id) {
            g_PartyFieldOrder[slot] = standby_id;
        }
        if (g_PartyBattleOrder[slot] == field_id) {
            g_PartyBattleOrder[slot] = standby_id;
        }
    }
    for (slot = 0; slot < D_801E6250; slot++) {
        if (D_801E6244[slot] == standby_id) {
            D_801E6244[slot] = field_id;
        }
    }
    return 0xFF;
}

MATCH void func_801DF6A8(void) {
    u8* cell;
    u8  count;
    u8  record;
    u8  slot;
    u16 x;
    u16 y;

    slot = 0;
    Menu_DrawClutStrip(g_WindowClut);
    count = Party_CountOrder(PARTY_ORDER_FIELD);
    MENU_DRAW_HEADER();
    if (count != 0) {
        do {
            record = g_CharSlot[g_PartyFieldOrder[slot]];
            Menu_DrawCharacterWindow(0x11, (slot * 0x36 + 0x3E) & 0xFFFE, record, (g_Characters[record].party_flags >> 1) & 1, 0);
            TEXT_Format(g_UITextFormatBuffer, D_801D0E60, slot + 1);
            UI_TextDrawGlyphString(26, (s16)(slot * 54 + 67), -((g_Characters[record].party_flags & 2) != 0) & 7, g_UITextFormatBuffer);
            slot += 1;
        } while (slot < count);
    }
    func_801DF00C(0x96, 0x3B);
    if (D_8014865A != 0x7F) {
        cell = &D_801E5BC8[(s8)D_8014865D * 0xC] + D_8014865A * 6;
        if (cell[4] != 0) {
            x = 0x7E;
            y = 0x30;
        } else {
            x = 0x80;
            y = 0x34;
        }
        Menu_DrawCursorFrame(MEM(u16, cell), MEM(u16, cell + 2), x, y, 0, 6);
    }
    cell = &D_801E5BC8[D_80148659 * 0xC] + D_80148658 * 6;
    if (cell[4] != 0) {
        x = 0x7E;
        y = 0x30;
    } else {
        x = 0x80;
        y = 0x34;
    }
    Menu_DrawCursorFrame(MEM(u16, cell), MEM(u16, cell + 2), x, y, 1, 6);
}

MATCH void func_801DF90C(void) {
    MenuClearScreenTile();
}

/* func_801DF978 */
MATCH void Menu_RunSkillInk(void) {
    SYS_DISPATCH_BYTE(g_SkillInkStepRoutines, g_MenuStep.sub_step);
}

/* File-local declarations: D_801E6260 and func_801E0F78 are not shared with other targets yet, so they stay owned by this translation unit. */

/* func_801DF9B4 */
MATCH void Menu_SkillInkOpen(void) {
    u8* counter;
    u8  count;

    func_801E0F78();
    counter    = &g_MenuStep.sub_step;
    count      = *counter;
    D_801E6260 = 0;
    *counter   = count + 1;
}

/* func_801DF9EC */
#ifdef NON_MATCHING
NON_MATCHING void Menu_SkillInkChooseCommand(void) {
    s32  input;
    s8   selected;
    u8   has_item;
    u16  item_count;
    u16* pressed;
    u8   v;

    selected                        = D_801E6260;
    g_UIPanelTasks[1].v.addr.unk_0B = 0xFF;
    g_UIPanelTasks[0].u.addr.unk_10 = selected + 0x73;
    if (g_UIPanelTasks[1].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[1].pos.vx + selected * 0x30;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[1].pos.vy + 4;
    } else {
        g_UIPanelTasks[21].active = 0;
    }

    pressed = &g_PadStates[0].pressed;
    input   = INPUT_GetRepeatedButtons(*pressed & (PADLleft | PADLright));
    if (input & (PADLleft | PADLright)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        D_801E6260 ^= 1;
    }
    if (*pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*(s8*)&D_801E6260 != 0) {
            has_item = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
            if (has_item == 0) {
                item_count = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0);
                if (item_count == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    return;
                }
            }
            has_item = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
            if (has_item == 0) {
                D_80148651++;
                D_8014865B = 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                D_801E625C                        = 0;
                g_UIPanelTasks[2].mode            = 13;
                g_UIPanelTasks[2].state           = 2;
                v                                 = 7;
                g_UIPanelTasks[2].active          = 1;
                g_UIPanelTasks[3].v.skills.mark   = 0xFF;
                g_UIPanelTasks[3].state           = 2;
                g_UIPanelTasks[2].pos.vy          = 116;
                g_UIPanelTasks[3].active          = 1;
                g_UIPanelTasks[3].v.skills.cursor = 0;
                g_UIPanelTasks[2].panel           = v;
                g_UIPanelTasks[3].mode            = 12;
                g_UIPanelTasks[2].pos.vx          = -150;
                g_UIPanelTasks[3].panel           = v;
                v                                 = D_801E6264[0];
                g_UIPanelTasks[3].v.skills.member = v;
                g_UIPanelTasks[3].flags           = 0;
                g_UIPanelTasks[2].v.addr.unk_0A   = v;
                g_UIPanelTasks[3].pos.vx          = 320;
                g_UIPanelTasks[3].pos.vy          = 62;
                D_80148652                        = 1;
                g_MenuStep.sub_step++;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_UIPanelTasks[1].v.addr.unk_0B = D_801E6260;
                D_80148654                      = 5;
                return;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[4].panel           = 7;
            g_UIPanelTasks[4].mode            = 11;
            g_BattleMessageState              = 3;
            g_UIPanelTasks[4].active          = 1;
            g_UIPanelTasks[4].v.skills.mark   = 0xFF;
            g_UIPanelTasks[4].v.skills.member = 0;
            g_UIPanelTasks[4].v.skills.cursor = 0;
            g_UIPanelTasks[4].flags           = 0;
            g_UIPanelTasks[4].pos.vx          = -170;
            g_UIPanelTasks[4].pos.vy          = 62;
            g_MenuStep.sub_step += 2;
        }
        g_UIPanelTasks[1].v.addr.unk_0B = D_801E6260;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        D_80148654 = 5;
        D_80148652 = 0;
    } else if (*pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[0].state   = 1;
        g_UIPanelTasks[1].state   = 1;
        g_UIPanelTasks[21].active = 0;
        has_item                  = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
        if (has_item == 0) {
            g_UIPanelTasks[6].state = 1;
        }
        D_80148654 = 5;
        D_80148651 = 4;
    }
}
#else
INCLUDE_ASM(Menu_SkillInkChooseCommand);
#endif

/* func_801DFDB8 */
MATCH void Menu_RunSkillInkSub2(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub2StepRoutines, g_MenuStep.state);
}

/* func_801DFDF4 */
MATCH void Menu_SkillInkSub2Step0(void) {
    s8*  toggle;
    u16* pad;
    s32  side;
    u8   ff;
    u8   count;
    u8   tbl;
    u8   tbl2;
    /* FAKE: pin keeps the shared constant 2 in the retail v1 home. */
    FAKE_REG(u8, two, "v1");

    toggle     = &D_8014865B;
    pad        = &g_PadStates[0].pressed;
    D_80148340 = 0x36;
    D_80148624 = 1;
    side       = 1 - *toggle;
    D_80148628 = D_80148334 + (side << 5) + 0xDE;
    D_8014862A = D_80148336 + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            D_801E625C = 0;
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 1, 0);
            two         = 2;
            D_80148379  = 7;
            D_8014837A  = 0xD;
            D_8014837B  = two;
            *D_80148378 = 1;
            tbl         = D_801E6264[D_801E625C];
            D_8014839F  = two;
            /* FAKE: the block steers regalloc */
            do {
                count      = D_80148652;
                D_8014837C = -0x96;
            } while (0);
            /* FAKE: the block steers regalloc */
            do {
                D_8014837E = 0x74;
                D_8014839E = 0xC;
                ff         = 0xFF;
                D_8014839D = 7;
                D_8014839C = 1;
                D_80148382 = tbl;
            } while (0);
            tbl2 = D_801E6264[D_801E625C];
            /* FAKE: the block steers the tail block's scheduling. */
            do {
                count++;
                D_801483A8 = ff;
                D_801483A0 = BATTLE_PARTY_STRIDE;
                D_801483A7 = 0;
                D_801483A9 = 0;
                D_801483A2 = 0x3E;
                D_80148652 = count;
                D_801483A6 = tbl2;
            } while (0);
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148651 -= 1;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148651 -= 1;
    }
}

/* func_801E0028 */
MATCH void Menu_SkillInkSub2Step1(void) {
    volatile u8* p;
    u8           val;

    SHOP_TICK_COUNTDOWN_AND_STEP();
}

/* func_801E006C */
MATCH void Menu_SkillInkSub2Step2(void) {
    s32 input;
    /* FAKE: pin keeps the shared 0xFF constant in a0, so its load schedules before the other constants. */
    FAKE_REG(s32, ff, "a0");

    UI_MessageSetVariable(0, 5, g_Characters[D_801E6264[D_801E625C]].name);
    D_80148340 = 0x75;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[21].pos.vx + 0x2A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + 7;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x32;
        D_801E625C              = D_801E625C - 1;
        if (((s8)D_801E625C) < 0) {
            D_801E625C = D_801E6258 - 1;
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x31;
        D_801E625C += 1;
        if ((D_801E625C) > (D_801E6258 - 1)) {
            D_801E625C = 0;
        }
    }
    g_UIPanelTasks[2].v.addr.unk_0A   = D_801E6264[D_801E625C];
    g_UIPanelTasks[3].v.skills.member = D_801E6264[D_801E625C];
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        input                             = 1;
        g_UIPanelTasks[3].state           = 3;
        g_UIPanelTasks[4].panel           = 7;
        g_UIPanelTasks[4].mode            = 0xB;
        g_BattleMessageState              = 2;
        ff                                = 0xFF;
        g_UIPanelTasks[3].v.skills.mark   = ff;
        g_UIPanelTasks[4].v.skills.mark   = ff;
        g_UIPanelTasks[2].state           = input;
        g_UIPanelTasks[4].active          = input;
        g_UIPanelTasks[4].v.skills.member = 0;
        g_UIPanelTasks[4].v.skills.cursor = 0;
        g_UIPanelTasks[4].pos.vx          = BATTLE_PARTY_STRIDE;
        g_UIPanelTasks[4].pos.vy          = 0x3E;
        g_UIPanelTasks[4].flags           = 0;
        (*((s8*)(&g_MenuStep.state)))++;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state = 1;
        g_UIPanelTasks[3].state = 1;
        (*((s8*)(&g_MenuStep.sub_step)))--;
    }
}

/* func_801E032C */
MATCH void Menu_SkillInkSub2Step3(void) {
    s32 input;
    s32 row;
    u8* cell;
    u8* entry;
    u8* cursor;
    u8* index;
    u8  previous;
    s8  next;

    entry      = (u8*)&g_Characters[g_UIPanelTasks[3].v.skills.member] + DECOMP_OFFSETOF(Character, abilities.skill) + g_UIPanelTasks[3].v.skills.cursor;
    D_80148340 = g_Abilities[*entry].description;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx + 7;
        row                       = g_UIPanelTasks[3].v.skills.cursor * 0xD + 0x1A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + row;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    cursor   = &g_UIPanelTasks[3].v.skills.cursor;
    previous = *cursor;
    if (input & PADLup) {
        next    = previous - 1;
        *cursor = next;
        if (next < 0) {
            *cursor = 0;
        }
    } else if (input & PADLdown) {
        next    = previous + 1;
        *cursor = next;
        if ((u8)next >= 0xA) {
            *cursor = 9;
        }
    }
    index = &g_UIPanelTasks[3].v.skills.cursor;
    if (previous != *index) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    g_UIPanelTasks[3].v.skills.mark = 0xFF;
    cell                            = (u8*)&g_Characters[g_UIPanelTasks[3].v.skills.member] + DECOMP_OFFSETOF(Character, abilities.skill) + *index;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_UIPanelTasks[3].v.skills.mark = *index;
        step                            = &D_80148652;
        (*step)++;
        return;
    }
    if (g_PadStates[0].pressed & PADRleft) {
        if (*cell != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Char_AbilityAdd(*cell, 0, 1, 0);
            *cell = 0;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state         = 2;
        g_UIPanelTasks[3].state         = 4;
        g_UIPanelTasks[3].v.skills.mark = 0xFF;
        g_BattleMessageState            = 1;
        step                            = &D_80148652;
        (*step)--;
    }
}

/* func_801E05E0 */
MATCH void Menu_SkillInkSub2Step4(void) {
    s32 pad;
    s32 cursor_y;
    u16 cue;
    u32 scroll;
    u32 scroll_hi;
    u8* item_ptr;
    u8* cursor_ptr;
    u8  slot;
    u8  swapped;
    u8  new_scroll;
    u8  old;

    D_80148340 = *(s16*)&g_Abilities[D_8014546C[D_801483CB]].description;
    D_80148624 = 1;
    D_80148628 = D_801483C4 + 7;
    cursor_y   = ((D_801483CB - D_801483CA) * 0xD) + 0x1A;
    D_8014862A = cursor_y + D_801483C6;
    pad        = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old        = D_801483CB;
    if (pad & PADLup) {
        if (old != 0) {
            D_801483CB -= 1;
        }
        if ((u8)D_801483CB < (u8)D_801483CA) {
            D_801483CD = 0xF0;
        }
    } else if (pad & PADLdown) {
        if (old < 0x7FU) {
            D_801483CB += 1;
        }
        if ((s32)D_801483CB >= (D_801483CA + 9)) {
            D_801483CD = 0x10;
        }
    } else if (pad & 4) {
        scroll = D_801483CA & BYTE_MASK;
        if (scroll == 0) {
            D_801483CB = 0;
        } else if (scroll < 9U) {
            D_801483CB -= D_801483CA;
            D_801483CA = 0;
        } else {
            D_801483CB -= 9;
            new_scroll = D_801483CA - 9;
            goto block_22;
        }
    } else if (pad & 8) {
        scroll_hi = D_801483CA & BYTE_MASK;
        if (scroll_hi == 0x77) {
            D_801483CB = 0x7F;
        } else {
            if (scroll_hi >= 0x6FU) {
                scroll     = D_801483CB + 0x77;
                D_801483CB = scroll - D_801483CA;
                new_scroll = 0x77;
            } else {
                D_801483CB += 9;
                new_scroll = D_801483CA + 9;
            }
        block_22:
            D_801483CA = new_scroll;
        }
    }
    cursor_ptr = &D_801483CB;
    if (old != *cursor_ptr) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (D_801483CD == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            item_ptr = (u8*)&g_Characters[D_801483A6] + DECOMP_OFFSETOF(Character, abilities.skill) + D_801483A7;
            slot     = D_8014546C[*cursor_ptr];
            if ((slot != 0) || (*item_ptr != 0)) {
                swapped                 = *item_ptr;
                *item_ptr               = slot;
                D_8014546C[*cursor_ptr] = swapped;
                cue                     = 0x103;
                goto block_32;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        cue = 0x106;
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        block_32:
            SND_SEPlay(cue);
            g_MenuStep.state -= 1;
        }
    }
}

/* func_801E092C */
MATCH void Menu_RunSkillInkSub3(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub3StepRoutines, g_MenuStep.state);
}

/* func_801E0968 */
MATCH void Menu_SkillInkSub3Step0(void) {
    u8* delay_ptr;
    u8  count;

    delay_ptr = &D_80148654;
    if (TIMER_EXPIRED(*delay_ptr)) {
        g_UIPanelTasks[5].panel         = 7;
        g_UIPanelTasks[5].mode          = 0xE;
        g_UIPanelTasks[5].active        = 1;
        g_UIPanelTasks[5].v.addr.unk_0B = 0xFF;
        g_UIPanelTasks[5].pos.vx        = 0xC8;
        g_UIPanelTasks[5].v.addr.unk_0A = 0;
        g_UIPanelTasks[5].pos.vy        = 0x3F;
        count                           = D_80148652;
        D_80148652                      = count + 1;
    }
}

/* func_801E09F4 */
MATCH void Menu_SkillInkSub3Step1(void) {
    s32 raw;
    s32 buttons;
    u16 sum;
    u8  count;
    u8* flag;
    u8  count2;
    u8* flag2;

    D_80148340                = 0x18;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[5].pos.vx + 5;
    sum                       = (g_UIPanelTasks[5].v.addr.unk_0A << 4) + 0x1A;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[5].pos.vy + sum;
    buttons                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (buttons & PADLup) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                            = g_UIPanelTasks[5].v.addr.unk_0A - 1;
        g_UIPanelTasks[5].v.addr.unk_0A = next;
        if ((s8)next < 0) {
            g_UIPanelTasks[5].v.addr.unk_0A = 2;
        }
    } else if (buttons & PADLdown) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                            = g_UIPanelTasks[5].v.addr.unk_0A + 1;
        g_UIPanelTasks[5].v.addr.unk_0A = next;
        if ((next & BYTE_MASK) >= 3U) {
            g_UIPanelTasks[5].v.addr.unk_0A = 0;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        raw = g_UIPanelTasks[5].v.addr.unk_0A & BYTE_MASK;
        if (raw == 0) {
            flag                            = &g_MenuStep.state;
            count                           = *flag;
            g_UIPanelTasks[5].v.addr.unk_0B = g_UIPanelTasks[5].v.addr.unk_0A;
            *flag                           = count + 1;
            return;
        }
        Menu_RunAbilityStockSort(raw);
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        flag2                    = &g_MenuStep.sub_step;
        g_UIPanelTasks[5].active = 0;
        count2                   = *flag2;
        g_BattleMessageState     = 4;
        *flag2                   = count2 - 2;
    }
}

#ifdef NON_MATCHING
/* Moves the ability-stock cursor and swaps two stock entries on confirm. */
/* func_801E0BAC */
NON_MATCHING void Menu_SkillInkSub3Step2(void) {
    s32 pad;
    s32 cursor_y;
    u32 scroll;
    u32 scroll_hi;
    u8* cursor_ptr;
    u8  slot;
    u8  swapped;
    u8  new_scroll;
    u8  old;

    D_80148340 = *(s16*)&g_Abilities[D_8014546C[D_801483CB]].description;
    D_80148624 = 1;
    D_80148628 = D_801483C4;
    cursor_y   = ((D_801483CB - D_801483CA) * 0xD) + 0x1A;
    D_8014862A = cursor_y + D_801483C6;
    pad        = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old        = D_801483CB;
    if (pad & PADLup) {
        if (old != 0) {
            D_801483CB -= 1;
        }
        if ((u8)D_801483CB < (u8)D_801483CA) {
            D_801483CD = 0xF0;
        }
    } else if (pad & PADLdown) {
        if (old < 0x7FU) {
            D_801483CB += 1;
        }
        if ((s32)D_801483CB >= (D_801483CA + 9)) {
            D_801483CD = 0x10;
        }
    } else if (pad & PADL1) {
        scroll = D_801483CA & BYTE_MASK;
        if (scroll == 0) {
            D_801483CB = 0;
        } else if (scroll < 9U) {
            D_801483CB -= D_801483CA;
            D_801483CA = 0;
        } else {
            D_801483CB -= 9;
            new_scroll = D_801483CA - 9;
            goto block_22; /* shared scroll join */
        }
    } else if (pad & PADR1) {
        scroll_hi = D_801483CA & BYTE_MASK;
        if (scroll_hi == 0x77) {
            D_801483CB = 0x7F;
        } else {
            if (scroll_hi >= 0x6FU) {
                scroll     = D_801483CB + 0x77;
                D_801483CB = scroll - D_801483CA;
                new_scroll = 0x77;
            } else {
                D_801483CB += 9;
                new_scroll = D_801483CA + 9;
            }
        block_22:
            D_801483CA = new_scroll;
        }
    }
    cursor_ptr = &D_801483CB;
    if (old != cursor_ptr[0]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (D_801483CD == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (cursor_ptr[1] == GAME_NONE) {
                if (D_8014546C[cursor_ptr[0]] != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    cursor_ptr[1] = cursor_ptr[0];
                    return;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            slot                      = D_8014546C[cursor_ptr[0]];
            swapped                   = D_8014546C[cursor_ptr[1]];
            D_8014546C[cursor_ptr[1]] = slot;
            D_8014546C[cursor_ptr[0]] = swapped;
            cursor_ptr[1]             = GAME_NONE;
            return;
        }
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            if (cursor_ptr[1] == GAME_NONE) {
                D_801483EF = GAME_NONE;
                g_MenuStep.state -= 1;
                return;
            }
            cursor_ptr[1] = GAME_NONE;
        }
    }
}
#else
INCLUDE_ASM(Menu_SkillInkSub3Step2);
#endif

/* func_801E0F28 */
MATCH void Menu_SkillInkWaitClose(void) {
    MenuTickCountdown();
}

MATCH void func_801E0F78(void) {
    u8 count;

    D_801E6258 = 0;
    for (count = 0; count < CHAR_INDEX_COUNT; count++) {
        if (g_Characters[count].party_flags & PARTY_FLAG_JOINED) {
            D_801E6264[D_801E6258++] = count;
        }
    }

    g_UIPanelTasks[0].panel          = 7;
    g_UIPanelTasks[0].mode           = 0;
    g_UIPanelTasks[0].state          = 2;
    g_UIPanelTasks[0].active         = 1;
    g_UIPanelTasks[0].v.addr.unk_0A  = 0;
    g_UIPanelTasks[0].pos.vx         = 0x14;
    g_UIPanelTasks[0].pos.vy         = -0x14;
    g_UIPanelTasks[1].panel          = 7;
    g_UIPanelTasks[1].mode           = 2;
    g_UIPanelTasks[1].state          = 2;
    g_UIPanelTasks[1].active         = 1;
    g_UIPanelTasks[1].v.addr.unk_0A  = 4;
    g_UIPanelTasks[1].v.addr.unk_0B  = 0xFF;
    g_UIPanelTasks[1].pos.vx         = 0x70;
    g_UIPanelTasks[1].pos.vy         = -0x14;
    g_UIPanelTasks[21].panel         = 7;
    g_UIPanelTasks[21].mode          = 3;
    g_UIPanelTasks[21].v.addr.unk_0A = 4;
    g_UIPanelTasks[21].active        = 0;
    if (!(Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) & BYTE_MASK)) {
        g_UIPanelTasks[6].panel  = 7;
        g_UIPanelTasks[6].mode   = 0x12;
        g_UIPanelTasks[6].state  = 2;
        g_UIPanelTasks[6].active = 1;
        g_UIPanelTasks[6].pos.vx = BATTLE_PARTY_STRIDE;
        g_UIPanelTasks[6].pos.vy = 0x26;
    }
}
