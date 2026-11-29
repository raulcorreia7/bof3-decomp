#include "battle_15.h"

s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask);

MATCH u8 func_800A3B6C(u8 battler_index, u8 selection_type, u16 input_mask) {
    s32 rate;
    s32 threshold;
    s32 rollSeed;
    s16 temp;
    u8  ret;

    rollSeed  = *(u16*)&D_801EC312;
    threshold = (rollSeed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = *(u16*)&D_801EC2F2;
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = Battle_GetElementResistance((selection_type & BYTE_MASK), (input_mask & ELEM_ALL));
    if (temp == -1) {
        ret = 0;
    } else {
        ret = (RANDOM_PERCENT()) >= ((threshold * rate * temp) / 10000);
    }
    return ret;
}
