#include "engine/slus/slus.h"

/* Returns the power of the weapon or armor row `item` selects. */
/* func_80166034 */
MATCH u8 Item_GetPower(u8 category, u8 item) {
    switch (category) {
        case ITEM_CATEGORY_ITEM:
        default:
            return 0;
        case ITEM_CATEGORY_WEAPON:
            return g_Weapons[item & BYTE_MASK].power;
        case ITEM_CATEGORY_ARMOR:
            return g_Armors[item & BYTE_MASK].power;
    }
}
