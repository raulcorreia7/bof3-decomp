#include "engine/game/00/game_00.h"

/* func_801A0490 */
MATCH u8* Area_EncounterFindZoneOf(s32 map_x, s32 map_y, s32 table_index) {
    s32 x;
    s32 y;
    u8* entry;
    u8* cursor;

    entry  = g_EncounterZones[table_index & HALF_MASK];
    x      = map_x & BYTE_MASK;
    y      = map_y & BYTE_MASK;
    cursor = entry + 3;
loop_1:
    if (x < *entry) {
        goto advance;
    }
    if (y < cursor[-2]) {
        goto advance;
    }
    if (cursor[-1] < x) {
        goto advance;
    }
    if (*cursor < y) {
    advance:
        cursor += 8;
        entry += 8;
        goto loop_1;
    }
    return entry;
}
