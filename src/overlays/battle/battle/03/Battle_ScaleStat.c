#include "battle_03.h"

/* func_801DE0AC */
MATCH s16 Battle_ScaleStat(s32 stat, s32 percent) {
    s32 value;

    value = (stat * percent) / 100;
    if (value >= 1000) {
        value = 999;
    }
    CLAMP_MIN(value, 0);
    return value;
}
