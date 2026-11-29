#include "battle_15.h"

/* func_800AF66C */
MATCH u32 Battle_IsInRange(BattleRange* range, u32 extent) {
    u32          half_value;
    BattleRange* work;
    u32          first;
    u32          second;

    half_value = extent >> 1;
    work       = SELF(BattleRange);
    first      = work->range_x + half_value - range->range_x;
    second     = work->range_y + half_value - range->range_y;
    if (extent >= first && extent >= second)
        return 1;
    return 0;
}
