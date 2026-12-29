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
    if (((AreaHook*)((u8*)g_AreaHooks.rows + offset))->map != current) {
        count += 1;
        offset += sizeof(AreaHook);
        if (count < 28) {
            goto scan_loop;
        }
    }
    if (count == 28) {
        return 0;
    }
    return PORT_EXPR(
        ((s8 (*)(s32, s32, s32, s32))g_AreaHooks.rows[count].handler)(handler_x & HALF_MASK, handler_y & HALF_MASK,
                                                                      offset, current),
        Area_CallTrigger(g_AreaHooks.rows[count].map, g_AreaHooks.rows[count].handler, handler_x, handler_y));
}
