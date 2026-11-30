/* The last save steps, the save slot drawing and formatting, and the inoculation menu. */
#include "shop_00.h"
#include "area/map.h"

/* func_801D5E88 */
MATCH void Menu_SaveWaitMessage(void) {
    volatile u8* p;
    u8           val;

    switch (D_801E60EC) {
        case SAVE_WAIT_PROBE:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9C);
            break;
        default:
        case SAVE_WAIT_OVERWRITE:
        case SAVE_WAIT_CREATE:
        case 24:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
            break;
        case SAVE_WAIT_FORMAT:
        case SAVE_WAIT_SCAN:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, D_801E60EC + 0x85);
            SAVE_DrawPortTabs(98, 76, D_801E60F8, g_SaveCardPort, 1);
            break;
    }
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    p   = &D_80148654;
    val = *p - 1;
    *p  = val;
    if (val == 0) {
        g_MenuStep.state = D_801E6094;
    }
}

/* func_801D6018 */
MATCH void Menu_SaveWaitAnswer(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        if (D_8014865B == 0) {
            count      = D_80148651;
            D_80148654 = 0;
            D_80148651 = count + 1;
        } else {
            D_80148651 = 3;
            D_80148652 = 0;
        }
    }
}

/* func_801D60B0 */
MATCH void Menu_InnClose(void) {
    u8* counter;
    u8  cursor;
    u8  count;

    counter = &D_80148654;
    cursor  = *counter;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - cursor * 20) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle);
    count = *counter;
    count++;
    *counter = count;
    if (count == 5) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        if (g_GameRequestFlags == AREA_LOAD_FLAG_SHOP || g_GameAreaId == AREA_ID_BLACK_SHIP || g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP) {
            D_8014865C = D_8014865F;
        }
    }
}

/* func_801D6184 */
MATCH void Shop_RunCampRest(void) {
    SYS_DISPATCH_BYTE(g_ShopCampRestStepRoutines, g_MenuStep.sub_step);
}

/* File-local declarations: frontend flag word, party-size byte, party pointer table, and helpers owned by this target or the executable overlay. */

/* func_801D61C0 */
MATCH void Shop_CampRestPauseMusic(void) {
    s16 value;
    s16 i;
    s16 next;

    if (SYS_TestFlag(g_SceneEventFlags, 119) != 0) {
        g_MenuStep.sub_step = 6;
        UI_MessageStartArea(MSG_AREA175_PICK_NICKNAME_TARGET);
        return;
    }
    if (g_ScenarioState.scenario_id != 0xE || SYS_TestFlag(*g_SceneFlags, 5) == 0) {
        SYS_SetFlag(g_SceneEventFlags, 119);
    }
    i = 0;
    do {
        value         = SsIsEos(0, i);
        D_801E6100[i] = value;
        if (value != 0) {
            SsSepPause(0, i);
            /* FAKE: the order fence keeps the next-value increment in the cue call's delay slot. */
            FAKE_ORDER_FENCE();
        }
        next = i + 1;
        i    = next;
    } while (next < 4);
    UI_ModeSet(UI_MODE_FADE_OUT);
    {
        u8* state;

        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* UI-owner row field behind the scratchpad row pointer. */
#define SPAD_ROW(type, offset) FIELD(type, g_Self, offset)

/* func_801D62DC */
MATCH void Shop_CampRestRestoreArea(void) {
    s32 offset;
    s32 base;
    u8  selection;
    u8  i;
    u8  track;
    u8* selection_ptr;

    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    func_801D6E94();
    if (g_GameAreaId == AREA_ID_ADULT_CAMP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP ||
        (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST && g_ScenarioState.scenario_id == 0xE && SYS_TestFlag(g_SceneFlags[0], 5) != 0)) {
        for (track = 0; track < 4; track++) {
            if (D_801E6100[track] != 0) {
                SsSepReplay(0, track);
            }
        }
    } else {
        selection_ptr  = &g_SndBGMId;
        *selection_ptr = 0xFF;
        selection      = 0;
        if (g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
            SYS_ClearFlag(selection_ptr - 0x101, 119);
            selection = 1;
        }
        if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST) {
            selection = 2;
        }
        g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
        g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        i = 0;
        if (g_Game.party_size != 0) {
            base = selection * 0x30;
            do {
                SELF_SET(((u8*)g_Game.members + i * BATTLE_PARTY_STRIDE));
                Party_MemberLoadSprite(g_Game.members[i].chr.character_id, i);
                Script_Select(SELF(Actor)->direction);
                offset                      = i * 0x10 + base;
                SELF(ShopSelection)->unk_34 = FIELD(s32, &D_801E537C, offset);
                SELF(ShopSelection)->unk_38 = FIELD(s32, &D_801E5380, offset);
                SELF(ShopSelection)->unk_3C = FIELD(s32, &D_801E5384, offset);
                SPAD_ROW(u8, 0x1u)          = 0;
                SPAD_ROW(u8, 0x2u)          = 0;
                SPAD_ROW(u8, 0x3u)          = 0;
                SPAD_ROW(u8, 0x4u)          = 0;
                i++;
            } while (i < g_PartySize);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        Area_InitMapRenderer();
        Area_RunSetupStream(*g_AreaLoads[g_GameAreaId]);
    }
    (*(s8*)&g_MenuStep.sub_step)++;
}

/* func_801D65A0 */
MATCH void Shop_CampRestPlayJingle(void) {
    u8 count;

    func_801D6E94();
    SND_XAStartStream(0, 1);
    count      = D_80148651;
    D_80148654 = 0x96;
    D_80148651 = count + 1;
}

/* func_801D65EC */
MATCH void Shop_CampRestWaitJingle(void) {
    ETC_ADVANCE_CUE_AFTER_COUNTDOWN(D_80148651);
}

/* func_801D6668 */
MATCH void Shop_CampRestWaitFade(void) {
    volatile u8* state;

    if (WINDOW_EFFECT_IDLE()) {
        func_801D68D0(0);
        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* func_801D66AC */
MATCH void Shop_CampRestDone(void) {
    g_MenuStep.step     = 1;
    g_MenuStep.sub_step = 0;
}

/* func_801D66C8 */
MATCH void Shop_CampRestWaitMessage(void) {
    if (g_UIWindowChannel & FRONTEND_FLAG_CONFIRM) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
    }
}

MATCH s32 func_801D66F8(u8* cursor_byte, s32 palette_index) {
    u8* counter;
    u8  count;

    ETC_DRAW_CURSOR(0x16, 0x85, 0xA);
}

#include "overlays/menu/shared/SAVE_DrawSlots.h"

MATCH void func_801D68D0(s32 reset_slots) {
    s32        index;
    s32        id;
    Character* slot;
    u16        max_hp;
    u16        max_ap;

    index = 0;
    do {
        id   = index & BYTE_MASK;
        slot = &g_Characters[id];
        if (reset_slots & BYTE_MASK) {
            slot->fatigue = 0;
            Char_ClearStatus(id, STATUS_CONFUSED | STATUS_POISONED, 0);
            slot->willpower = slot->stats.willpower;
        }
        slot->inoculations = 0;
        Char_RebuildStats(slot);
        max_hp             = slot->stats.max_hp;
        max_ap             = slot->stats.max_ap;
        slot->inoculations = 0;
        slot->hp           = max_hp;
        slot->ap           = max_ap;
        Char_ClearStatus(id, STATUS_LOW_HP, 0);
        index += 1;
    } while ((index & BYTE_MASK) < 8U);
    if ((SYS_TestFlag((u8*)g_Characters + 0xBE4, 4) != 0) && (SYS_TestFlag((u8*)g_Characters + 0xBE7, 4) == 0) && (((u8*)g_Characters)[0xB8B] < 0x1EU)) {
        ((u8*)g_Characters)[0xB8B] = 0;
    }
}

/* Save fields written over the unused bytes at SaveData+0xCA0. */
typedef struct SaveSlotSummary {
    u8        name[CHARACTER_NAME_LENGTH];
    u8        party_order[PARTY_SLOT_COUNT];
    u8        level;
    u8        window_style;
    u8        unk_0A;
    u8        pad_0B;
    GameClock play_clock;
    u32       exp;
    u8        event_flag;
    u8        pad_15[3];
} SaveSlotSummary;

ASSERT_SIZE(SaveSlotSummary, 0x18);

/* The pad masks the save keeps at SaveData+0xCBC. */
typedef struct SaveInputMasks {
    u16 mask[9];
} SaveInputMasks;

#define SAVE_INPUT_MASKS (*(SaveInputMasks*)&g_SaveData.unk_C84[0x38])

/* The resident save image: the bytes that end where the battle-magic script table starts. */
#define SAVE_IMAGE_SIZE  0x1E00
#define SAVE_IMAGE_ADDR  (BMAGIC_SCRIPT_TABLE - SAVE_IMAGE_SIZE)

/* Fills the save summary and the saved party position, then copies the save data into the save image and sums it. */
MATCH void SAVE_BuildSlotImage(void) {
    u16              i;
    s32              mode;
    s32              sum;
    u8*              dst;
    u8*              src;
    SaveData*        work;
    SaveSlotSummary* summary;
    Character*       leader;

    SAVE_FormatSlot();
    func_801EF27C(1, 0x13, g_UITextFormatBuffer);
    g_SaveData.scene_state    = g_ScenarioState;
    g_SaveData.checksum       = 0;
    g_SaveData.script_vars[0] = g_ScriptVars[0];
    g_SaveData.script_vars[1] = g_ScriptVars[1];
    g_SaveData.script_vars[2] = g_ScriptVars[2];
    g_SaveData.script_vars[3] = g_ScriptVars[3];
    g_SaveData.entry_x        = (u32)g_Game.members[0].pos.x.fixed;
    g_SaveData.entry_y        = (u32)g_Game.members[0].pos.y.fixed;
    g_SaveData.area_id        = g_GameAreaId;
    g_SaveData.entry_facing   = g_Game.members[0].facing;
    for (i = 0; i < 9; i++) {
        SAVE_INPUT_MASKS.mask[i] = g_InputMasks[i];
    }
    work    = &g_SaveData;
    summary = (SaveSlotSummary*)&work->unk_C84[0x1C];
    leader  = &work->characters[0];
    strncpy((s8*)summary->name, (s8*)leader->name, CHARACTER_NAME_LENGTH);
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[0][i] == 4) {
            mode = g_SaveData.emi_loaded_character_index & 0x7F;
            if (mode != 5 && mode != 0xC) {
                summary->party_order[i] = 0xB;
                continue;
            }
        }
        summary->party_order[i] = g_SaveData.party.order[0][i];
    }
    summary->level        = leader->level;
    summary->play_clock   = work->play_clock;
    summary->window_style = work->window_style;
    summary->unk_0A       = work->unk_7B[0];
    summary->exp          = leader->exp;
    summary->event_flag   = SYS_TestFlag(g_SaveData.scene_event_flags, 0x92U);
    sum                   = 0;
    dst                   = MEM_PTR(u8, SAVE_IMAGE_ADDR);
    src                   = (u8*)&g_SaveData;
    D_80145025            = (u8)g_Game.flags;
    for (i = 0; i < SAVE_BLOCK_SIZE; i++) {
        *dst++ = *src;
        sum += *src++;
    }
    for (; i < SAVE_IMAGE_SIZE; i++) {
        *dst++ = 0;
    }
    D_800C1A70 = sum;
    if (g_SaveSlotFirst == g_SaveSlotCount) {
        g_SaveSlotCount += 1;
    }
    func_801D6CE4(g_SaveSlotFirst, (u8*)&g_SaveData);
}

MATCH void func_801D6CE4(u8 slot_index, u8* source_record) {
    g_SaveSlots[slot_index] = *(SaveSlotRow*)(source_record + 0xCA0);
}

MATCH void func_801D6D6C(s32 strip_x, s32 strip_y) {
    u16 x;
    u16 y;
    s32 i;

    x = strip_x;
    y = strip_y;
    UI_WindowDraw((x + 4), (y + 4), 82, 72, 0, g_WindowStyle);
    Menu_DrawPanelFrame(x, y, 9, 8);
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        /* The inner u16 cast keeps the sum grouped as the retail code does. */
        WinDrawCueText(x + 28, (u16)((u8)i * 20 + 11 + y), (i & BYTE_MASK) + 0xD2);
    }
    UI_CursorDraw((x + 0x1C) & HALF_MASK, (y + 0xD + D_801E60F0 * 0x14) & HALF_MASK, 0);
}

MATCH void func_801D6E94(void) {
    MenuClearScreenTile();
}

/* One 0x18-byte shop filter record: the 0x10-byte key and the packed count word. */
typedef struct ShopFilter {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 count;
} ShopFilter;

MATCH void func_801D6F00(void) {
    ShopFilter* record;
    s32         count;
    u8          i;
    u32         value;
    s32         masked;
    u32         shift;
    s32         bumped;
    s32         offset;
    u32*        count_word;

    g_SaveSlotFirst = SAVE_ScanDirectory((char*)D_801D0C94, 0x10);
    D_801E610C      = 0;
    count           = 0;
    i               = 0;
    if (g_SaveSlotFirst != 0) {
        do {
            offset     = i * 0x18;
            count_word = (u32*)((u8*)&D_8018E9A4 + offset);
            value      = *count_word;
            shift      = value >> 13;
            masked     = count & BYTE_MASK;
            if ((value & 0x1FFF) != 0) {
                bumped = masked + 1;
                count  = bumped + shift;
            } else {
                count = masked + shift;
            }
            record = (ShopFilter*)g_SaveCardDirectory + i;
            if (strncmp((char*)record, (char*)D_801D0C20, 0x10) == 0) {
                ((ShopFilter*)g_SaveCardDirectory)[D_801E610C] = *record;
                D_801E610C += 1;
            }
            i += 1;
        } while (i < g_SaveSlotFirst);
    }
    D_801E60FC      = 0xF - count;
    g_SaveSlotCount = D_801E610C;
}

/* func_801D7080 */
MATCH void SAVE_FormatSlot(void) {
    u8 i;

    for (i = 0; i < 64; i++) {
        g_UITextFormatBuffer[i] = 0;
    }
    TEXT_Format(g_UITextFormatBuffer, D_801D0C98, D_801E5434[D_801E6108], D_801E5434[g_PlayClock.hours / 10], D_801E5434[g_PlayClock.hours % 10], D_801E5434[g_PlayClock.minutes / 10],
                D_801E5434[g_PlayClock.minutes % 10], D_801E5434[g_Characters[CHAR_INDEX_RYU].level / 10], D_801E5434[*MEM_PTR(u8, SHOP_CLOCK_SECONDS_ADDR) % 10]);
}

/* Source record block of the slot copy. */

/* func_801D7208 */
MATCH void Menu_ClearSaveSlots(void) {
    SaveSlotRow* slot;
    u8*          first;
    u8           i;
    u8           j;
    s32          offset;

    first                           = &g_SaveSlots[0].bytes.card_index;
    g_SaveSlots[2].bytes.card_index = GAME_NONE;
    g_SaveSlots[1].bytes.card_index = GAME_NONE;
    *first                          = 0xFF;
    slot                            = g_SaveSlots;
    for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
        i = 0;
        if (g_SaveSlotCount != 0) {
            do {
                offset = i * 24;
                if ((&D_8018E9A1)[offset] - '0' == j) {
                    SAVE_AccessFile(1, &g_SaveCardDirectory[offset], 1, 0x1C, 0xEA0);
                    *slot                  = *(SaveSlotRow*)0x800C26A0;
                    slot->bytes.card_index = i;
                }
                i++;
            } while (i < g_SaveSlotCount);
        }
        slot++;
    }
}

/* func_801D7344 */
MATCH void Menu_RunInoculation(void) {
    SYS_DISPATCH_BYTE(g_InoculationStepRoutines, g_MenuStep.sub_step);
}

/* func_801D7380 */
MATCH void Menu_InoculationSlideIn(void) {
    u8* timer;
    u8  count;
    u8  state;

    timer = &D_80148654;
    if (*timer == 6) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    func_801D8050(1);
    Menu_DrawInoculationWindow(D_80148656, (*timer << 5) + 0x98, 63, 0, 0xFF);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        D_80148656          = 0;
        *timer              = 0;
        D_80148655          = 0;
        D_8014865F          = 0;
        g_MenuStep.state    = 0;
        state               = g_MenuStep.sub_step;
        g_MenuStep.sub_step = state + 1;
    }
}

/* func_801D7444 */
MATCH void Menu_InoculationChooseMember(void) {
    u8* cursor;
    u8  count;
    u8  index;
    s32 input;

    count = Party_CountOrder(PARTY_ORDER_FIELD);
    func_801D8050(0);
    WinDrawCueText(28, 21, 0x63);
    cursor = &D_80148656;
    Menu_DrawInoculationWindow(*cursor, 152, 63, 0, 0xFF);
    Menu_DrawCursorFrame(17, ((s8)*cursor * 0x36 + 0x3E) & 0xFFFE, 128, 52, 1, 6);

    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        index   = *cursor + 1;
        *cursor = index;
        if ((s8)index >= (s8)count) {
            *cursor = 0;
        }
    }
    if (input & PADLup) {
        u8* prev;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        prev  = &D_80148656;
        index = *prev - 1;
        *prev = index;
        if ((s8)index < 0) {
            *prev = count - 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_Characters[g_Game.members[(s8)D_80148656].character_index].inoculations != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            D_8014865B = 1;
            D_8014865F = 2;
            D_80148654 = 0x3C;
            D_80148651 += 6;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            D_8014865D = 0;
            D_80148651 += 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_8014865B = 0xF;
        D_80148651 = 6;
        D_80148654 = 0x3C;
    }
}

/* func_801D76B8 */
MATCH void Menu_InoculationChooseType(void) {
    s32 input;
    u8* cursor;
    u8  id;

    func_801D8050(0);
    cursor = &D_8014865D;
    WinDrawCueText(28, 21, (u16)((s8)*cursor + 0x65));
    Menu_DrawInoculationWindow(D_80148656, 152, 63, 0, 0xFF);
    Menu_DrawCursorFrame(17, ((s8)D_80148656 * 0x36 + 0x3E) & 0xFFFE, 128, 52, 0, 6);
    UI_CursorDraw(155, (s8)*cursor * 0xD + 0x44, 0);
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        (*cursor)++;
        if ((s8)*cursor >= 8) {
            *cursor = 0;
        }
    }
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (--(*(s8*)&D_8014865D) < 0) {
            *(s8*)&D_8014865D = 7;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        id = g_Game.members[(s8)D_80148656].character_index;
        if (g_Zenny < (g_Characters[id].level * 10)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            D_8014865B = 0xB;
            D_8014865F = 0xC;
            D_80148654 = 0x3C;
            D_80148651 += 5;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            D_8014865B = 0;
            D_80148651 += 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        (*(s8*)&D_80148651)--;
    }
}

/* func_801D7960 */
MATCH void Menu_InoculationConfirm(void) {
    u8*  state;
    u32* turns_left;

    func_801D8050(0);
    WinDrawCueText(28, 21, 0x6D);
    state = &D_80148656;
    Menu_DrawInoculationWindow(state[0], 152, 63, 0, D_8014865D);
    Menu_DrawCursorFrame(17, ((s8)state[0] * 0x36 + 0x3E) & 0xFFFE, 128, 52, 0, 6);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (D_8014865B != 0) {
            u8 turns;

            turns_left = &g_Zenny;
            turns      = g_Characters[g_Game.members[(s8)state[0]].character_index].level;
            D_8014865B = 0xC;
            D_80148654 = 0x3C;
            D_80148651 += 2;
            *turns_left -= turns * 0xA;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148651 -= 2;
    }
}

/* func_801D7AE4 */
MATCH void Menu_InoculationSlideOut(void) {
    u8 count;

    func_801D8050(1);
    Menu_DrawInoculationWindow(D_80148656, D_80148654 * 0x20 + 0x98, 63, 0, 0xFF);
    count      = D_80148654 + 1;
    D_80148654 = count;
    if (count == 7) {
        D_80148654          = 0;
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
    }
}

/* func_801D7B74 */
MATCH void Menu_InoculationDoneMessage(void) {
    u8* state;

    state = &D_80148656;
    Menu_DrawInoculationWindow(state[0], 152, 63, 0, D_8014865D);
    func_801D8050(0);
    Menu_DrawCursorFrame(17U, (((s8)state[0] * 0x36) + 0x3E) & 0xFFFE, 128, 52, 0U, 6);
    if (func_801D81B4(state + 5, 15) & BYTE_MASK) {
        g_Characters[g_Game.members[(s8)state[0]].character_index].inoculations = 1 << (s8)D_8014865D;
        Char_RebuildStats(&g_Characters[g_Game.members[(s8)state[0]].character_index]);
        D_80148651 -= 4;
    }
}

/* func_801D7CC8 */
MATCH void Menu_InoculationQuitMessage(void) {
    volatile u8* slot;
    u8           count;

    slot = &D_80148656;
    Menu_DrawInoculationWindow(*slot, 152, 63, 0, 0xFF);
    func_801D8050(0);
    if ((func_801D81B4((u8*)(slot + 5), 16) & BYTE_MASK) != 0) {
        count      = D_80148651;
        D_80148654 = 0;
        D_80148651 = count - 2;
    }
}

/* func_801D7D48 */
MATCH void Menu_InoculationRefuseMessage(void) {
    u8* slot;

    slot = &D_80148656;
    Menu_DrawInoculationWindow(*slot, 152, 63, 0, 0xFF);
    func_801D8050(0);
    Menu_DrawCursorFrame(17, (((s8)*slot * 0x36) + 0x3E) & 0xFFFE, 128, 52, 1, 6);
    if (func_801D81B4(slot + 5, D_8014865F) & BYTE_MASK) {
        D_80148651 -= 6;
    }
}

#include "overlays/menu/shared/Menu_SwapBytes.h"

/* The per-slot shop byte arrays (stride 0x140), the item records addressed by byte offset (stride 0xA4), the shop caption buffer and the panel helpers are declared by shop_00.h; func_8014F800 is declared by gfx/prim.h. */
/* func_801D7E1C */
MATCH void Menu_DrawInoculationWindow(u8 slot, s32 x, s32 y, s32 style, u8 cursor) {
    u8  item;
    s32 rec;
    /* FAKE: the retail build homes the x copy in s4 and reuses x's s2 for gx; unpinned the allocator merges x and xpos into one pseudo (82.98). */
    FAKE_REG(s32, xpos, "s4");
    s32 sel;
    u32 enabled;
    u32 value;
    s16 gx;
    s16 row_y;
    s32 i;

    enabled = style & BYTE_MASK;
    UI_WindowDraw(x + 3, y + 3, 158, 112, 0, enabled);
    Menu_DrawPanelFrame(x, y, 18, 13);
    item  = g_Game.members[slot].character_index;
    value = g_Characters[item].level * 10;
    xpos  = x;
    row_y = y + 6;
    if (g_Zenny < value || g_Characters[item].inoculations != 0) {
        sel = 7;
    } else {
        sel = -(enabled != 0) & 0x7;
    }
    i   = 0;
    /* The x - x term keeps x live across the xpos copy, so the allocator keeps the copy instruction instead of merging xpos with x. */
    rec = item * 164 + x - x;
    gx  = xpos + 8;
    do {
        if (((((u8*)&g_Characters[0].inoculations)[rec] >> (u8)i) & 0x1) || (u8)i == cursor) {
            UI_TextDraw(gx, row_y, UI_TEXT_HIGHLIGHT, TEXT_LENGTH_MAX, UI_MessageGetText((i & BYTE_MASK) + 0xDE));
        } else {
            UI_TextDraw(gx, row_y, sel & BYTE_MASK, TEXT_LENGTH_MAX, UI_MessageGetText((i & BYTE_MASK) + 0xDE));
        }
        TEXT_Format(g_UITextFormatBuffer, D_801D0CDC, value & HALF_MASK);
        g_UITextFormatBuffer[3] = 0x60;
        UI_TextDrawAscii((xpos + 112), row_y, sel & BYTE_MASK, g_UITextFormatBuffer);
        i++;
        row_y += 0xD;
    } while ((u8)i < 8);
}

/* Target-local declarations; the module header is owned elsewhere. */

MATCH void func_801D8050(s32 panel_x) {
    s32 s2;
    s16 s0;
    s32 s1;
    u32 cnt;
    u8  id;
    u8  call_arg4;

    if (panel_x & BYTE_MASK) {
        s2 = D_80148654;
    } else {
        s2 = 0;
    }
    s0        = s2 & BYTE_MASK;
    call_arg4 = g_WindowStyle;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - (s0 * 0xA)) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, call_arg4);
    s1 = 0;
    s0 = s0 << 5;
    s0 = 0x11 - s0;
loop:
    cnt = Party_CountOrder(PARTY_ORDER_FIELD);
    if ((s1 & BYTE_MASK) < (cnt & BYTE_MASK)) {
        id = g_Game.members[(s1 & BYTE_MASK)].character_index;
        if (g_Characters[id].inoculations != 0) {
            Menu_DrawCharacterWindow(s0 & HALF_MASK, (((s1 & BYTE_MASK) * 0x36) + 0x3E) & 0xFFFE, id, 1, 0);
        } else {
            Menu_DrawCharacterWindow(s0 & HALF_MASK, (((s1 & BYTE_MASK) * 0x36) + 0x3E) & 0xFFFE, id, 0, 0);
        }
        s1 += 1;
        goto loop;
    }
    Menu_DrawZennyWindow((s2 << 5) + 0xB4, 0x26, 0, g_Zenny);
}

MATCH u8 func_801D81B4(u8* cursor_byte, s32 palette_index) {
    u8* counter;
    u8  count;

    ETC_DRAW_CURSOR(0x14, 0x63, 0x3C);
}
