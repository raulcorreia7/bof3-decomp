#include "battle_15.h"

/* func_800AC704 */
MATCH s32 Battle_FindEnemySlotById(s32 enemy_id) {
    s32 index;
    s32 offset;

    index = 0;
    while ((index & BYTE_MASK) < 8U) {
        offset = (index & BYTE_MASK) * 136;
        if (MEM_PTR(u8, 0x800E4050u)[offset] == (enemy_id & BYTE_MASK)) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 255;
}
