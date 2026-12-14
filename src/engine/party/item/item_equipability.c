#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Every mask Item_GetEquipability answers passes through the host. */
#define EQUIPABILITY_ANSWER(mask) HOOK_VALUE(HOOK_CAN_EQUIP, (u8)(mask), category, item)

/* Returns the equipability byte of the weapon, armor or accessory row `category`/`item` selects; the other categories return 0xFF. Item_GetFlags and Item_GetIcon read the flags and type bytes of the same rows. */
/* func_80165EC0 */
MATCH u8 Item_GetEquipability(u8 category, u8 item) {
    switch (category) {
        case ITEM_CATEGORY_WEAPON:
            return EQUIPABILITY_ANSWER(g_Weapons[item & BYTE_MASK].header.equipability);
        case ITEM_CATEGORY_ARMOR:
            return EQUIPABILITY_ANSWER(g_Armors[item & BYTE_MASK].header.equipability);
        case ITEM_CATEGORY_ACCESSORY:
            return EQUIPABILITY_ANSWER(g_Accessories[item & BYTE_MASK].header.equipability);
        case ITEM_CATEGORY_ITEM:
        case ITEM_CATEGORY_VITAL:
        default:
            return EQUIPABILITY_ANSWER(0xFF);
    }
}
