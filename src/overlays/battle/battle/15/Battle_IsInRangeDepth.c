#include "battle_15.h"

/* func_800AF5FC */
MATCH s32 Battle_IsInRangeDepth(BattleRange* target, u32 extent) {
    BattleRange* work;
    u32          half_value;
    u32          span;
    u32          first;
    u32          second;

    work       = SELF(BattleRange);
    span       = (work->unk3E + (extent >> 9)) - target->unk3E;
    half_value = extent >> 1;
    first      = work->range_x + half_value - target->range_x;
    second     = work->range_y + half_value - target->range_y;
    if (extent >= first && extent >= second && (extent >> 8) >= (span & HALF_MASK)) {
        return 1;
    }
    return 0;
}
