#include "engine/slus/slus.h"

/* Resolves one item record from its category and item. */
/* func_80165D48 */
MATCH u8* Item_GetRecord(s32 category, s32 item_id) {
    switch (category & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            return (u8*)&g_Items[item_id & BYTE_MASK];
        case ITEM_CATEGORY_WEAPON:
            return (u8*)&g_Weapons[item_id & BYTE_MASK];
        case ITEM_CATEGORY_ARMOR:
            return (u8*)&g_Armors[item_id & BYTE_MASK];
        case ITEM_CATEGORY_ACCESSORY:
            return (u8*)&g_Accessories[item_id & BYTE_MASK];
        case ITEM_CATEGORY_VITAL:
            return (u8*)&g_VitalItems[item_id & BYTE_MASK];
    }
}
