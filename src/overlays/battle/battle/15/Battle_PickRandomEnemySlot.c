#include "battle_15.h"

/* func_800A955C */
MATCH u8 Battle_PickRandomEnemySlot(void) {
    u8  choices[8];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 3u; slot < 11u; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            choices[count] = slot;
            count += 1u;
        }
    }

    random_value = rand();

    return choices[random_value % count];
}
