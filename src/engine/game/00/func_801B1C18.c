#include "game_00.h"

MATCH s32 func_801B1C18(s32 x, s32 y, s32 mode) {
    s16 value;
    s32 i;
    s32 px;
    s32 py;
    s32 span_x;
    s32 span_y;
    s8  dir_x;
    s8  dir_y;

    span_x = abs(x - g_Game.members[0].pos.x.fixed) >> 15;
    span_y = abs(y - g_Game.members[0].pos.y.fixed) >> 15;
    if (FIX_INT(x) > g_Game.members[0].pos.x.part.integer) {
        dir_x = 1;
    } else {
        dir_x = -(FIX_INT(x) < g_Game.members[0].pos.x.part.integer);
    }
    if (FIX_INT(y) > g_Game.members[0].pos.y.part.integer) {
        dir_y = 1;
    } else {
        dir_y = -(FIX_INT(y) < g_Game.members[0].pos.y.part.integer);
    }
    for (i = 0; i <= span_x; i++) {
        /* The tracked height cell is the s16 at +0xA of the pair base; both
         * probes read it through the pair they walk, hence the two offsets. */
        px    = g_Game.members[0].pos.x.fixed + dir_x * (i << 15);
        value = Area_HeightRead(px, y);
        if (abs(COORD_INT(g_Game.members[0].pos.z) - value) >= 0x41) {
            return 0;
        }
        if (Game_TestPlacement(px, y, mode & BYTE_MASK, value) & BYTE_MASK) {
            return 0;
        }
    }
    for (i = 0; i <= span_y; i++) {
        py    = g_Game.members[0].pos.y.fixed + dir_y * (i << 15);
        value = Area_HeightRead(x, py);
        if (abs(COORD_INT(g_Game.members[0].pos.z) - value) >= 0x41) {
            return 0;
        }
        if (Game_TestPlacement(x, py, mode & BYTE_MASK, value) & BYTE_MASK) {
            return 0;
        }
    }
    return 1;
}
