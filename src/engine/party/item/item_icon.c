#include "engine/slus/slus.h"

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
