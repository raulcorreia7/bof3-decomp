#include "batl_end_00.h"

/* func_801EF6C0 */
MATCH s32 Battle_HasMidasStone(void) {
    u8 slot;

    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0) {
            if ((g_Game.members[slot].chr.equip.accessories[0] == ACCESSORY_MIDAS_STONE) || (g_Game.members[slot].chr.equip.accessories[1] == ACCESSORY_MIDAS_STONE)) {
                return 1;
            }
        }
    }

    return 0;
}
