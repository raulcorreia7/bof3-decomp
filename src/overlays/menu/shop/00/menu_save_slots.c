/* The save slots: the slot list, the slot image and the slot format. */
#include "shop_00.h"
#include "area/map.h"

MATCH static s32 func_801D66F8(u8* cursor_byte, s32 palette_index) {
    u8* counter;
    u8  count;

    ETC_DRAW_CURSOR(0x16, 0x85, 0xA);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/SAVE_DrawSlots.inc.c"

static void SAVE_FormatSlot(void);

MATCH void Shop_RestoreParty(s32 reset_slots) {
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
    u8        window_clut;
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
    u8*              dest;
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
    for (i = 0; i < ARRAY_COUNT(SAVE_INPUT_MASKS.mask); i++) {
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
    summary->window_clut  = work->window_clut;
    summary->exp          = leader->exp;
    summary->event_flag   = SYS_TestFlag(g_SaveData.scene_event_flags, 0x92U);
    sum                   = 0;
    dest                  = MEM_PTR(u8, SAVE_IMAGE_ADDR);
    src                   = (u8*)&g_SaveData;
    D_80145025            = (u8)g_Game.flags;
    for (i = 0; i < SAVE_BLOCK_SIZE; i++) {
        *dest++ = *src;
        sum += *src++;
    }
    for (; i < SAVE_IMAGE_SIZE; i++) {
        *dest++ = 0;
    }
    D_800C1A70 = sum;
    if (g_SaveSlotFirst == g_SaveSlotCount) {
        g_SaveSlotCount += 1;
    }
    Menu_SaveCopySlotRow(g_SaveSlotFirst, (u8*)&g_SaveData);
}

MATCH void Menu_SaveCopySlotRow(u8 slot_index, u8* source_record) {
    g_SaveSlots[slot_index] = *(SaveSlotRow*)(source_record + 0xCA0);
}

MATCH void Menu_InnDrawChoiceWindow(s32 strip_x, s32 strip_y) {
    u16 x;
    u16 y;
    s32 i;

    x = strip_x;
    y = strip_y;
    UI_WindowDraw((x + 4), (y + 4), 82, 72, UI_WINDOW_STYLE_PLAIN, g_WindowStyle);
    Menu_DrawPanelFrame(x, y, 9, 8);
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        /* The inner u16 cast keeps the sum grouped as the retail code does. */
        WinDrawCueText(x + 28, (u16)((u8)i * 20 + 11 + y), (i & BYTE_MASK) + 0xD2);
    }
    UI_CursorDraw((x + 0x1C) & HALF_MASK, (y + 0xD + D_801E60F0 * 0x14) & HALF_MASK, 0);
}

MATCH void Shop_ClearScreenTile(void) {
    Menu_ClearScreenTile();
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
MATCH static void SAVE_FormatSlot(void) {
    u8 i;

    for (i = 0; i < 64; i++) {
        g_UITextFormatBuffer[i] = STRING_END;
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
                    *slot                  = MEM(SaveSlotRow, 0x800C26A0);
                    slot->bytes.card_index = i;
                }
                i++;
            } while (i < g_SaveSlotCount);
        }
        slot++;
    }
}

char D_801D0C68[] = "BOF3-%02d/%02d/%02d";
