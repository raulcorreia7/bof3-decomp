#include "engine/slus/slus.h"
#include "hooks/text.h"

/* Resolves one item record from its category and item. */
/* func_80165D48 */
MATCH u8* Item_GetRecord(s32 category, s32 item_id) {
    switch (category & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            return HOOK_ITEM_RECORD(category, item_id, (u8*)&g_Items[item_id & BYTE_MASK]);
        case ITEM_CATEGORY_WEAPON:
            return HOOK_ITEM_RECORD(category, item_id, (u8*)&g_Weapons[item_id & BYTE_MASK]);
        case ITEM_CATEGORY_ARMOR:
            return HOOK_ITEM_RECORD(category, item_id, (u8*)&g_Armors[item_id & BYTE_MASK]);
        case ITEM_CATEGORY_ACCESSORY:
            return HOOK_ITEM_RECORD(category, item_id, (u8*)&g_Accessories[item_id & BYTE_MASK]);
        case ITEM_CATEGORY_VITAL:
            return HOOK_ITEM_RECORD(category, item_id, (u8*)&g_VitalItems[item_id & BYTE_MASK]);
    }
}

/* An armor row's type (shield, helmet, body) is its icon index. */
/* func_80165E04 */
MATCH s32 Item_GetIcon(ItemCategory category, s32 item_id) {
    s32 category_byte;

    category_byte = category;
    switch (category_byte & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            return g_Items[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_WEAPON:
            return g_Weapons[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_ARMOR:
            return g_Armors[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_ACCESSORY:
            return g_Accessories[item_id & BYTE_MASK].type & 0xF;
    }
}

/* An armor row's type (shield, helmet, body) is its icon index. */
/* func_80165E04 */
MATCH s32 Item_GetIcon(ItemCategory category, s32 item_id) {
    s32 category_byte;

    category_byte = category;
    switch (category_byte & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            return g_Items[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_WEAPON:
            return g_Weapons[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_ARMOR:
            return g_Armors[item_id & BYTE_MASK].type & 0xF;
        case ITEM_CATEGORY_ACCESSORY:
            return g_Accessories[item_id & BYTE_MASK].type & 0xF;
    }
}
