/* The actor movement init and step. */
#include "engine/slus/slus.h"

/* Seeds the work area from the selected handler entry: the size byte sets the hold counter and the two velocity dividers, and mode 2 instead publishes the direction vector into the movement globals. */
/* func_8015C2D4 */
MATCH s8 Actor_MovementInit(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    u8  size;
    s32 abs_x;
    s32 abs_y;
    u8  span;

    ReturnValueIfZero(ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, ((ScriptState*)entry)->move_mode, 0), 0);
    size = g_RouteSpeedScale[((u8*)entry)[4]];
    if (size == 0) {
        return 0;
    }
    abs_y              = abs(dir_y);
    SELF(Actor)->timer = 0;
    span               = abs_y;
    abs_x              = abs(dir_x);
    if (abs_x >= abs_y) {
        span = abs_x;
    }
    if (span != 0) {
        SELF(Actor)->param.value = span - 1;
    } else {
        SELF(Actor)->param.value = 0;
    }
    SELF(Actor)->counter = 16 / size;
    SELF(Actor)->vel.z   = Shl32(vz_start, 8);

    if ((u8)(Actor_GetOwner()) != 2) {
        if (span != 0) {
            SELF(Actor)->vel.x = (Shl32(dir_x, 15)) / (SELF(Actor)->counter * span);
            SELF(Actor)->vel.y = (Shl32(dir_y, 15)) / (SELF(Actor)->counter * span);
        } else {
            SELF(Actor)->vel.y = 0;
            SELF(Actor)->vel.x = 0;
        }
        SELF(Actor)->vars[1] = 1;
    } else {
        g_AreaCameraSpeed           = size * 8;
        g_AreaCameraHeightDelta     = 0;
        g_AreaCamera.scroll_x.fixed = g_PartyPos.x.fixed + (Shl32(dir_x, 15));
        g_AreaCamera.scroll_y.fixed = g_PartyPos.y.fixed + (Shl32(dir_y, 15));
        SELF(Actor)->vars[1]        = 2;
    }
    return 1;
}

/* It keeps the larger ground height in the z integer, and when counter runs out it writes 0x10 divided by the byte from g_RouteSpeedScale into counter, or calls Actor_ApplyVelocity and sets unk_04 to 3. */
/* func_8015C540 */
MATCH s8 Actor_MovementStep(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags) {
    Actor* work;
    s32    speed;
    s16    height;
    u8     count;
    s32    sum;

    work              = SELF(Actor);
    speed             = work->vel.z;
    sum               = work->pos.x.fixed;
    count             = work->counter - 1;
    work->pos.x.fixed = sum + work->vel.x;
    work->pos.y.fixed += work->vel.y;
    COORD_INT(work->pos.z) += work->vel.z >> 8;
    work->counter = count;
    work->vel.z   = speed + vz_delta;
    height        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (SELF(Actor)->vel.z < 0 && height > COORD_INT(SELF(Actor)->pos.z)) {
        COORD_INT(SELF(Actor)->pos.z) = height;
        if (flags & 0x2) {
            SELF(Actor)->vars[1] = 0;
            return 0;
        }
    }
    if (SELF(Actor)->vel.z <= 0 && speed >= 0 && landing_script != GAME_NONE) {
        if (SELF(Actor)->vars[3] != 6) {
            SELF(Actor)->mirror = flags & 0x1;
        }
        Script_Request(landing_script);
    }
    if (SELF(Actor)->counter == 0) {
        if (SELF(Actor)->param.value != 0) {
            if (PORT_EXPR(0, ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, ((ScriptState*)entry)->move_mode, 0) ==
                                 0)) {
                Actor_ApplyVelocity();
                SELF(Actor)->vars[1] = 3;
                Actor_TurnRampStep((void*)entry);
                return 1;
            }
            SELF(Actor)->counter = 0x10 / g_RouteSpeedScale[((ScriptState*)entry)->move_mode];
            SELF(Actor)->param.value -= 1;
        } else {
            Actor_ApplyVelocity();
            SELF(Actor)->vars[1] = 3;
        }
    }
    Actor_TurnRampStep((void*)entry);
    return 1;
}
