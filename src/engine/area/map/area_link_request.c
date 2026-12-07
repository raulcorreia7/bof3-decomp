/* The area link request at a cell and the checks that follow it. */
#include "engine/game/00/game_00.h"
#include "menu/save_data.h"

typedef struct {
    u8                 pad_00[0x20]; /* 0x00-0x1F */
    GameLocale*        entries;      /* 0x20 */
    GameLocaleChoice** keys;         /* 0x24 */
    u8*                counts;       /* 0x28 */
    u8                 pad_2C[4];    /* 0x2C-0x2F */
    u8                 outer;        /* 0x30 */
} GameLocaleBank;

/* Finds the area link at a map cell and makes its destination the pending area change; true when none. */
/* func_801A0048 */
MATCH bool Area_RequestLinkAtCell(s32 cell_x, s32 cell_y) {
    GameLocale*       link;
    GameLocaleChoice* choice;
    s32               n;
    s32               i;
    s32               count;
    GameLocaleBank*   bank;
    u32               x;
    u32               y;

    n = ((GameLocaleBank**)g_AreaLoads)[g_GameAreaId]->outer;
    for (; n >= 0; n--) {
        link = &((GameLocaleBank**)g_AreaLoads)[g_GameAreaId]->entries[n];
        for (i = link->span - 1; i >= 0; i--) {
            if (link->mode != 0) {
                if ((cell_x & BYTE_MASK) == link->cx && (cell_y & BYTE_MASK) == link->cy + i) {
                    goto found;
                }
            } else if ((cell_x & BYTE_MASK) == link->cx + i && (cell_y & BYTE_MASK) == link->cy) {
                goto found;
            }
            continue;
        found:
            if (link->key == 0xFFFF) {
                bank   = ((GameLocaleBank**)g_AreaLoads)[g_GameAreaId];
                choice = bank->keys[link->index];
                count  = bank->counts[link->index];
                for (n = 0; n < count; n++, choice++) {
                    if (SYS_TestFlag(g_SaveData.scene_flag_rows[choice->flag_row], choice->flag_bit) != 0) {
                        break;
                    }
                }
                x                 = choice->x;
                g_GameEntryAreaId = choice->area_id;
                y                 = choice->y;
                g_GameEntryPosX   = (x << 8) & 0xFF8000;
                g_GameEntryPosY   = (y << 8) & 0xFF8000;
                g_GameEntryFacing = choice->facing;
            } else {
                g_GameEntryAreaId = link->key;
                g_GameEntryPosX   = (link->index << 8) & 0xFF8000;
                g_GameEntryPosY   = (link->alt << 8) & 0xFF8000;
                g_GameEntryFacing = link->type;
            }
            g_ScratchPad.cells.bytes[1] = (g_GameEntryFacing >> 4) & 7;
            g_GameEntryFacing &= 0x8F;
            Area_PickEntryRequestType();
            func_801A0380(D_80143F16, D_80143F1A, g_GameEntryAreaId);
            return false;
        }
    }
    return true;
}

/* func_801A02E8 */
MATCH void Area_PickEntryRequestType(void) {
    u16* seed;
    s32  i;

    seed = (u16*)&g_GameEntryAreaId;
    for (i = 0; i < 11; i++) {
        if (*seed == D_801C8384[i]) {
            g_GameRequestType = 11;
            return;
        }
    }
    if (i == 11) {
        g_GameRequestType = UI_MODE_FADE_IN;
    }
}

MATCH u8 func_801A0348(s16 map_x, s16 map_y) {
    return Area_EncounterFindZoneOf(map_x, map_y, g_GameAreaId)[5];
}

MATCH void func_801A0380(s16 x, s16 y, u16 type) {
    u8* cursor;
    u8* entry;
    s32 done;
    u8* record;
    u8  result;
    s32 count;
    s32 limit;
    u8* table;
    s32 index;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    if (g_Game.flags & 0x80) {
        result = g_SaveData.snd_bgm_id;
    } else {
        record = Area_EncounterFindZoneOf(x, y, type);
        if (record[7] == 0) {
            result = record[6];
        } else {
            index = record[6] << 3;
            count = D_80181E44[index];
            /* FAKE: statement boundary keeps the retail register order and schedule. */
            do {
                done = 0;
            } while (0);
            entry = *(u8**)(D_80181E40 + index);
            if (count > 0) {
                table  = (u8*)g_SaveData.scene_flag_rows; /* the row offset is added first: retail's addu order */
                limit  = count;
                cursor = entry + 2;
                do {
                    if (SYS_TestFlag((void*)((*(cursor - 1) * SCENE_FLAG_ROW_BYTES) + (u32)table), *cursor) != 0) {
                        break;
                    }
                    done += 1;
                    cursor += 3;
                    entry += 3;
                } while (done < limit);
            }
            result = *entry;
        }
    }
    g_GamePrevSelection = result;
}
