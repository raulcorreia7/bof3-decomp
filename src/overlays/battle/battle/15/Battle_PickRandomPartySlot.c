#include "battle_15.h"

/* func_800AB68C */
MATCH u8 Battle_PickRandomPartySlot(u8 excluded_slot) {
    u8  choices[8];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if ((Battle_SlotIsBlocked(slot) == 0u) && (excluded_slot != slot)) {
            choices[count] = slot;
            count += 1u;
        }
    }

    random_value = rand();

    return choices[random_value % count];
}
