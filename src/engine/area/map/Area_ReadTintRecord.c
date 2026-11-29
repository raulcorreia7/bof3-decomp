#include "engine/slus/slus.h"

typedef union PaletteTint {
    u32 raw;
    s8  deltas[4];
} PaletteTint;

MATCH void Area_ReadTintRecord(u8* record) {
    PaletteTint value;
    u32         masks;
    u32         lo;
    u32         hi;
    s32         red;
    s32         green;
    s32         blue;
    s8          found;

    found = Area_TestCondition(*(s16*)record);
    record += 4;
    masks = *(u32*)record;
    record += 4;
    lo = masks & HALF_MASK;
    hi = masks >> 16;
    if (found) {
        value.raw = *(u32*)record;
        red       = value.deltas[0];
        green     = value.deltas[1];
        blue      = value.deltas[2];
    } else {
        blue  = 0;
        green = 0;
        red   = 0;
    }
    Area_PaletteApplyTint(lo, hi, red, green, blue);
}
