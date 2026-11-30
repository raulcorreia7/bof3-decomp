/* The facing snap of an actor. */
#include "engine/game/00/game_00.h"

/* func_801BB8E8 */
MATCH void Actor_SnapFacing(u8 arg_a, u8 arg_b, u8 arg_c) {
    Actor* work;
    u8     current;

    work    = SELF(Actor);
    current = work->direction;

    if (current & 0x1) {
        return;
    }

    if (current == arg_a) {
        work->direction = arg_c;
    } else if (current == arg_b) {
        work->direction = arg_c;
    } else {
        work->direction = arg_c ^ 0x4;
    }
}

/* func_801BB934 */
MATCH bool Actor_SnapFacingByCells(s32 first_index, s32 second_index, s8 route_value, s32 expected_value) {
    s32 expected;

    expected = expected_value & BYTE_MASK;
    if (((u8*)&g_ScratchPad)[first_index & BYTE_MASK] == expected) {
        if (((u8*)&g_ScratchPad)[second_index & BYTE_MASK] == expected) {
            return true;
        }
        SELF(Actor)->direction = route_value;
    } else if (((u8*)&g_ScratchPad)[second_index & BYTE_MASK] == expected) {
        SELF(Actor)->direction = (route_value ^ 0x4);
    }
    return false;
}
