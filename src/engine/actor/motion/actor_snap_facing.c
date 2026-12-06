/* The facing snap of an actor. */
#include "engine/game/00/game_00.h"

/* func_801BB8E8 */
MATCH void Actor_SnapFacing(u8 first_facing, u8 second_facing, u8 facing) {
    Actor* work;
    u8     current;

    work    = SELF(Actor);
    current = work->direction;

    if (current & 0x1) {
        return;
    }

    if (current == first_facing) {
        work->direction = facing;
    } else if (current == second_facing) {
        work->direction = facing;
    } else {
        work->direction = facing ^ 0x4;
    }
}

/* func_801BB934 */
MATCH bool Actor_SnapFacingByCells(s32 first_index, s32 second_index, s8 route_value, s32 expected_value) {
    s32 expected;

    expected = expected_value & BYTE_MASK;
    if (g_ScratchPad.cells.bytes[first_index & BYTE_MASK] == expected) {
        if (g_ScratchPad.cells.bytes[second_index & BYTE_MASK] == expected) {
            return true;
        }
        SELF(Actor)->direction = route_value;
    } else if (g_ScratchPad.cells.bytes[second_index & BYTE_MASK] == expected) {
        SELF(Actor)->direction = (route_value ^ 0x4);
    }
    return false;
}
