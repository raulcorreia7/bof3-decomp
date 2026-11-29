#include "battle_03.h"

/* func_801DE144 */
MATCH s16 Battle_ScaleRate(s32 base, s32 percent) {
    s32 value;

    value = (base * percent) / 100;
    if (value >= 101) {
        value = 100;
    }
    CLAMP_MIN(value, 0);
    return value;
}
