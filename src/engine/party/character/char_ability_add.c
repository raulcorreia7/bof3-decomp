#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Stores the value in the first empty slot of a byte table. */
/* func_801651DC */
MATCH s32 Char_AbilityAdd(s32 ability_id, s32 character_index, s32 to_stock, s32 mode) {
    u8* table;
    s32 limit;
    s32 index;
    s32 type;

    type = ability_id & BYTE_MASK;
    if (type == 0)
        return 0;
    if ((to_stock & BYTE_MASK) == 0) {
        limit = 10;
        table = Char_GetAbilities(character_index, type, mode);
    } else {
        limit = 128;
        table = g_SaveData.ability_stock;
    }
    index = 0;
    if ((limit & BYTE_MASK) != 0) {
        do {
            if (*table == 0) {
                *table = ability_id;
#if HOOK_PROVIDER_ENABLED
                if ((to_stock & BYTE_MASK) != 0) {
                    Char_ApplyAutoSortAbilityStock();
                } else if ((mode & BYTE_MASK) == 0) {
                    Char_ApplyAutoSortAbilities((u8)(character_index & BYTE_MASK), (u8)(g_Abilities[type].type & 0x3));
                }
#endif
                return 1;
            }
            table++;
            index++;
        } while ((index & BYTE_MASK) < (u32)(limit & BYTE_MASK));
    }
    return 0;
}

#if HOOK_PROVIDER_ENABLED
static void Char_SortAbilityBuffer(u8* list, u8 count, s32 order) {
    u8 i;
    u8 j;
    u8 tmp;

    if (order != HOOK_SORT_ORDER_AP_DESC && order != HOOK_SORT_ORDER_AP_ASC) {
        return;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (list[j] == 0 && list[j + 1] != 0) {
                tmp         = list[j];
                list[j]     = list[j + 1];
                list[j + 1] = tmp;
            }
        }
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (list[j] != 0 && list[j + 1] != 0) {
                bool swap = (order == HOOK_SORT_ORDER_AP_DESC)
                                ? (g_Abilities[list[j]].cost < g_Abilities[list[j + 1]].cost)
                                : (g_Abilities[list[j]].cost > g_Abilities[list[j + 1]].cost);
                if (swap) {
                    tmp         = list[j];
                    list[j]     = list[j + 1];
                    list[j + 1] = tmp;
                }
            }
        }
    }
}

void Char_ApplyAutoSortAbilities(u8 character_index, u8 ability_type) {
    s32        order;
    Character* record;
    u8*        list;

    if (character_index >= CHAR_INDEX_COUNT || ability_type >= 4) {
        return;
    }
    order  = HOOK_VALUE(HOOK_SORT_ORDER, HOOK_SORT_ORDER_NONE, HOOK_SORT_LIST_ABILITIES_HEAL + (s32)ability_type);
    record = &g_SaveData.characters[character_index];
    switch (ability_type) {
        case ABILITY_TYPE_HEAL:
            list = record->abilities.healing;
            break;
        case ABILITY_TYPE_ASSIST:
            list = record->abilities.assist;
            break;
        case ABILITY_TYPE_ATTACK:
            list = record->abilities.attack;
            break;
        case ABILITY_TYPE_SKILL:
            list = record->abilities.skill;
            break;
        default:
            return;
    }
    Char_SortAbilityBuffer(list, 10, order);
}

void Char_ApplyAutoSortAllAbilities(void) {
    u8 character_index;
    u8 ability_type;

    for (character_index = 0; character_index < CHAR_INDEX_COUNT; character_index++) {
        for (ability_type = 0; ability_type < 4; ability_type++) {
            Char_ApplyAutoSortAbilities(character_index, ability_type);
        }
    }
}

void Char_ApplyAutoSortAbilityStock(void) {
    s32 order;

    order = HOOK_VALUE(HOOK_SORT_ORDER, HOOK_SORT_ORDER_NONE, HOOK_SORT_LIST_ABILITY_STOCK);
    Char_SortAbilityBuffer(g_SaveData.ability_stock, ABILITY_STOCK_SLOT_COUNT, order);
}
#endif
