#include "engine/game/00/game_00.h"

/* func_801ABA24 */
/* Runs one facing-script opcode. */
/* func_801ABA24 */
MATCH u8 Script_OpsRunFace(ScriptState* sub, ScriptStream target, u8 value) {
    u8  action;
    u8  result;
    u32 mode;
    /* FAKE: work pointer pinned to a0, the retail home. */
    FAKE_REG(Actor*, work, "a0");

    action = target[sub->cursor];
    switch (action) {
        case ACTOR_SCRIPT_FACE_SELECT_BASE_14:
            result = (SELF(Actor)->direction & 0x7) + 0x14;
            break;
        case ACTOR_SCRIPT_FACE_SELECT_BASE_1C:
            result = (SELF(Actor)->direction & 0x7) + 0x1C;
            break;
        case ACTOR_SCRIPT_FACE_SELECT_BASE_24:
            result = (SELF(Actor)->direction & 0x7) + 0x24;
            break;
        case ACTOR_SCRIPT_FACE_SELECT_BASE_2C:
            result = (SELF(Actor)->direction & 0x7) + 0x2C;
            break;
        case ACTOR_SCRIPT_FACE_AXIS_BASE_34:
            work   = SELF(Actor);
            mode   = work->direction;
            result = ((mode >> 1) & 0x3) | 0x34;
            goto set_route;
        case ACTOR_SCRIPT_FACE_AXIS_BASE_10:
            work   = SELF(Actor);
            mode   = work->direction;
            result = ((mode >> 1) & 0x3) | 0x10;
        set_route:
            mode &= 6;
            mode += 1;
            work->direction = mode;
            break;
        case ACTOR_SCRIPT_FACE_SELECT_FACING:
        default:
            result = SELF(Actor)->direction & 0x7;
            break;
    }
    sub->flags |= ACTOR_INTERACTION_SCRIPT_RUNNING;
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    Script_Select(result);
    return SELF(Actor)->direction;
}
