#include "battle_03.h"

/* func_801DD7D8 */
MATCH s32 Battle_WrapTargetIndex(s32 max_index, s32 min_index, s32 index) {
    int low_below_current;

    low_below_current = max_index < index;
    if (min_index > index) {
        return max_index;
    }
    if (low_below_current) {
        return min_index;
    }
    return index;
}
