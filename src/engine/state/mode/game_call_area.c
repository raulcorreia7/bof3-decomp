#include "engine/game/00/game_00.h"

/* func_801A8CB4 */
MATCH s8 Game_CallArea(s32 handler_x, s32 handler_y) {
    s32 count;
    s32 offset;
    s32 current;

    count   = 0;
    current = LOHU(g_GameAreaId);
    offset  = 0;
scan_loop:
    if (g_AreaHooks.bytes[offset] != current) {
        count += 1;
        offset += 8;
        if (count < 28) {
            goto scan_loop;
        }
    }
    if (count == 28) {
        return 0;
    }
    return (*(s8(**)(s32, s32, s32, s32))(&g_AreaHooks.bytes[(count * 8) + 4]))(handler_x & HALF_MASK,
                                                                                handler_y & HALF_MASK, offset, current);
}
