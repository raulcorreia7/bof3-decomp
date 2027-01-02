/* The occupied-ahead test and the turn run of an actor. */
#include "engine/game/00/game_00.h"

/* func_801A3AC8 */
/* Returns whether another actor or a party member stands on the cell ahead. */
/* func_801A3AC8 */
MATCH bool Actor_IsAheadOccupied(Actor* record) {
    Actor* rec;
    u8     route;
    s32    x;
    s32    y;
    s32    pos_x;
    s32    pos_y;

    rec   = record;
    route = rec->direction & 0x7;
    pos_x = rec->pos.x.fixed + g_FacingStepOffsets[route].x;
    x     = pos_x;
    pos_y = rec->pos.y.fixed + g_FacingStepOffsets[route].y;
    y     = pos_y;
    if (Actor_FindInRange(x, y, SELF(Actor)->voice_flags.scene_flag) == -1) {
        return Game_FindPartyMemberAt(x, y, SELF(Actor)->voice_flags.scene_flag) != -1;
    }
    return 1;
}

/* func_801A3B7C */
/* Mode 10: turns the actor one facing at a time toward its target facing, then resumes the saved mode. */
/* func_801A3B7C */
MATCH void Actor_RunTurn(void* entity) {
    u8  target;
    u8  current;
    s32 sel;

    if (SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) {
        SELF(Actor)->direction = ((Actor*)entity)->target_direction;
    }

    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->counter--;
        return;
    }

    target  = ((Actor*)entity)->target_direction;
    current = SELF(Actor)->direction;
    if (target == current) {
        SELF(Actor)->header.mode = SELF(Actor)->vars[0];
        if (!(SELF(Actor)->option_flags & ACTOR_OPT_NO_TARGET)) {
            if ((Actor_IsAheadBlocked(entity) & BYTE_MASK) != 0u) {
                SELF(Actor)->direction &= 7u;
                SELF(Actor)->counter = 0u;
                return;
            }
        }
        Area_MoveActorRoute((ScriptState*)&((Actor*)entity)->interaction_flags, SELF(Actor)->direction);
        SELF(Actor)->direction |= 8u;
        ((Actor*)entity)->interaction_flags |= ACTOR_INTERACTION_MOVING;
        SELF(Actor)->counter = SELF(Actor)->timer >> 1;
        return;
    }

    sel = -1;
    if (((target - current) & 0x7) < 4) {
        sel = 1;
    }

    SELF(Actor)->counter   = 3u;
    current                = SELF(Actor)->direction;
    SELF(Actor)->vel.y     = 0;
    SELF(Actor)->vel.x     = 0;
    SELF(Actor)->direction = (current + sel) & 0x7u;
    ((Actor*)entity)->interaction_flags |= ACTOR_INTERACTION_MOVING;
}
