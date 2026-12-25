#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801AF494 */
MATCH bool Item_PassesTest(u8 test, u8 character_id, u8 category, u8 item_id) {
    u8 index;

    if (item_id == ITEM_NOTHING) {
        return false;
    }
    switch (test) {
        case ITEM_TEST_ANY:
            return true;
        case ITEM_TEST_TARGET_BOTH:
            if (category != ITEM_CATEGORY_ITEM) {
                return false;
            }
            index = item_id;
            if ((g_Items[index].flags & ITEM_TARGET_BOTH) == 0) {
                return false;
            }
            if (index != ITEM_FAERIE_TIARA) {
                return true;
            }
            if ((Area_CellGetCode(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y)) &
                 BYTE_MASK) == 0xAE) {
                /* probe matched: the predicate holds */
                break;
            }
            return false;
        case ITEM_TEST_SELECTABLE:
            if (Item_GetFlags(category, item_id) & ITEM_TARGET_SELECTABLE) {
                break;
            }
            return false;
        case ITEM_TEST_SELLABLE:
            if ((Item_GetFlags(category, item_id) & ITEM_UNSELLABLE) == 0) {
                break;
            }
            return false;
        case ITEM_TEST_EQUIPPABLE:
            if (((Item_GetEquipability(category, item_id) & BYTE_MASK) >> Seam_SafeShiftCount(character_id)) & 0x1) {
                break;
            }
            return false;
        default:
            return true;
    }
    return true;
}
