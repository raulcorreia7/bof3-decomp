/* The facing offset and the scroll start of a route. */
#include "engine/game/00/game_00.h"
#include "platform/port.h"

/* func_801C5DFC */
MATCH void Area_SetFacingOffsetX(u8 route_index) {
    s16 step;
    s32 scale;
    s32 x;
    s32 y;

    ReturnIfOob(route_index, FACING_COUNT);
    ReturnIfOob(g_ScrollActor.script_state.move_mode, ROUTE_SPEED_SCALE_COUNT);
    if ((route_index == 2) || (route_index == 6)) {
        g_AreaCameraSpeed = 4;
    } else {
        g_AreaCameraSpeed = 8;
    }
    /* The retail build reloads the step table at each use: a non-const view keeps the three reads separate. */
    step              = g_AreaCameraSpeed * ((u8*)g_RouteSpeedScale)[g_ScrollActor.script_state.move_mode];
    scale             = DivSafe(0x80, step);
    g_AreaCameraSpeed = step;
    x = g_PartyX + g_FacingOffsets[route_index].x * ((u8*)g_RouteSpeedScale)[g_ScrollActor.script_state.move_mode] *
                       scale * g_ScrollActor.script_state.steps;
    /* FAKE: a const view lets the scheduler hoist the y table load above the x store; the retail build keeps it after. */
    do {
        g_PartyX = x;
    } while (0);
    y = g_PartyY + g_FacingOffsets[route_index].y * ((u8*)g_RouteSpeedScale)[g_ScrollActor.script_state.move_mode] *
                       scale * g_ScrollActor.script_state.steps;
    g_AreaScrollTargetX      = x;
    g_PartyY                 = y;
    g_AreaScrollTargetY      = y;
    g_ScrollActor.base.vel.z = DivSafe(TO_COORD(Area_HeightSample(g_PartyX, g_PartyY) - g_ScrollHeight),
                                       DivSafe(0x80, g_AreaCameraSpeed) * g_ScrollActor.script_state.steps);
    g_AreaCameraHeightDelta  = 0;
}

/* func_801C601C */
MATCH void Area_ScrollStartRoute(u8 route_index) {
    s32 first;
    s16 dist;

    Scene_ClearMemberState((GameReset*)&g_ScrollActor.script_state.flags);
    first                                   = g_AreaCamera.scroll_x.fixed;
    g_ScrollActor.script_state.move_mode    = 3;
    g_ScrollActor.script_state.script_index = route_index;
    g_ScrollActor.script_state.direction |= 0x80;
    g_PartyPos.x.fixed      = g_AreaScrollTargetX;
    g_PartyPos.y.fixed      = g_AreaCamera.scroll_y.fixed;
    dist                    = Area_HeightSample(first, g_AreaScrollTargetY);
    COORD_INT(g_PartyPos.z) = dist;
    Area_ScrollAdvance(dist);
    g_AreaScrollMode           = 1;
    g_AreaScrollStep           = 0;
    g_ScrollActor.base.vars[0] = 0;
}
